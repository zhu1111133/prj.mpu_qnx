//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      src/main.cpp
/// @brief     Main process of State Management
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT ALL
#include "bosch/vrte/stm/logging.hpp"
#include "bosch/vrte/stm/version.hpp"

#include "ara/core/initialization.h"
#include "ara/exec/execution_client.h"
#include "ara/log/logger.h"
#include "bosch/vrte/stm/cm/componentmanagerproject.hpp"
#include "bosch/vrte/stm/ecucfg/configmanagerproject.hpp"
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/eh/eventhandlerproject.hpp"
#include "bosch/vrte/stm/eh/eventnames.hpp"
#include "bosch/vrte/stm/eventnamesgenerated.hpp"
#include "bosch/vrte/stm/fgm/functiongroupmanagerproject.hpp"
#include "bosch/vrte/stm/nm/networkmanagerproject.hpp"
#include "bosch/vrte/stm/osm/operationalstatemanagerproject.hpp"
#include "bosch/vrte/stm/persistency/persistencyhandler.hpp"
#include "bosch/vrte/stm/pluginmanager/idebugplugin.hpp"
#include "bosch/vrte/stm/pluginmanager/plugin.hpp"
#include "bosch/vrte/stm/processconfig.hpp"
#include "bosch/vrte/stm/sh/supervisionhandlerproject.hpp"
#include "bosch/vrte/stm/sm/startupmanagerproject.hpp"

#ifdef STM_USES_STATIC_LINKING
#include "plugins/cm/fsmexamplecomponent/fsmexamplecomponentimpl.hpp"
#include "plugins/cm/lookupdefault/lookupdefaultimpl.hpp"
#include "plugins/external_interfaces/component_state_request/componentstaterequestplugin.hpp"
#include "plugins/external_interfaces/component_state_status/componentstatestatusplugin.hpp"
#include "plugins/external_interfaces/diagnostic_conversation/diagnosticconversationplugin.hpp"
#include "plugins/external_interfaces/diagnostic_monitor/diagnosticmonitorplugin.hpp"
#include "plugins/external_interfaces/function_groups/triggerinout_defaultfg/triggerinout_defaultfgplugin.hpp"
#include "plugins/external_interfaces/function_groups/triggerinout_machinestate/triggerinout_machinestatefgplugin.hpp"
#include "plugins/external_interfaces/network_state/network_state_plugin.hpp"
#include "plugins/external_interfaces/osm_state_notifier/triggeroutosmstateskeletonplugin.hpp"
#include "plugins/external_interfaces/trigger_internal_states/triggerinternalstatesplugin.hpp"
#include "plugins/fgm/fsmdefaultfg/fsmdefaultfgplugin.hpp"
#include "plugins/fgm/fsmmachinefg/fsmmachinefgplugin.hpp"
#include "plugins/fgm/fsmplatformfg/fsmplatformfgplugin.hpp"
#include "plugins/osm/fsmmanagerosm/fsmmanagerosmimpl.hpp"
#include "plugins/osm/fsmmanagerosm/fsmmanagerosmplugin.hpp"
#include "plugins/phm/phmsupervision/phmreporterplugin.hpp"
#endif

#include <atomic>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#include <getopt.h>
#include <iomanip>
#include <iostream>
#include <signal.h>
#include <sstream>
#include <thread>
#include <vector>

#include "ara/runtime.h"

// ara ::phm header files
#include <ara/core/string_view.h>
// Include the header files which contain the definition of PHM library functions and classes
#include "ara/phm/supervised_entity.h"
// Include the generated header files for the Supervised Entities and Health Channels

#include "ara/phm/supervised_entities/se0_stm_main.h"
// namespace with non-generated phm code
using namespace ara::phm;
using namespace ara::phm::supervised_entities;

using namespace bosch::vrte::stm;

#ifndef _GIT_HASH_
#define _GIT_HASH_ "UNTRACKED_RELEASE"
#endif

#define LOGFILE_PATH "/tmp/STM.traces"

static std::atomic<bool> g_stop{false};
static std::ofstream     g_stream_logfile(LOGFILE_PATH, std::ios::out | std::ios::trunc);

struct loggerContainer
{
    ara::core::String                 ctxId;
    ara::core::String                 ctxDescription;
    std::shared_ptr<ara::log::Logger> logger;
};

static std::map<CLogger::Context, loggerContainer> g_loggerContexts = {
    {CLogger::Context::ALL, {"ALL", "State Management", nullptr}},
    {CLogger::Context::CM, {"CM", "State Management - Component Manager", nullptr}},
    {CLogger::Context::EH, {"EH", "State Management - Event Handler", nullptr}},
    {CLogger::Context::FGM, {"FGM", "State Management - Function Group Manager", nullptr}},
    {CLogger::Context::OSM, {"OSM", "State Management - Operational State Manager", nullptr}},
    {CLogger::Context::SM, {"SM", "State Management - Startup Manager", nullptr}},
    {CLogger::Context::PLG, {"PLG", "State Management - Plugin Manager", nullptr}},
    {CLogger::Context::CFG, {"CFG", "State Management - Configuration Manager", nullptr}},
    {CLogger::Context::NMS, {"NMS", "State Management - Network Manager", nullptr}},
    {CLogger::Context::SH, {"SH", "State Management - Supervision Handler", nullptr}}};

static void s_signal_handler(int signal_value)
{
    if (signal_value == SIGTERM)
    {
        g_stop = true;
    }
}

static void die(const char* msg)
{
    perror(msg);
    exit(EXIT_FAILURE);
}

static void s_catch_signals(void)
{
    struct sigaction action;
    action.sa_handler = s_signal_handler;
    action.sa_flags   = 0;

    if (sigemptyset(&action.sa_mask) < 0)
    {
        die("sigemptyset");
    }

    if (sigaction(SIGTERM, &action, NULL) < 0)
    {
        die("sigaction");
    }
}

static constexpr std::chrono::milliseconds g_mainLoopSleep(1000);

/// @brief Get ara:log Logger for STM context.
/// @param f_context        context
static ara::log::Logger& get_logger(CLogger::Context f_context)
{
    auto it = g_loggerContexts.find(f_context);

    if (it != g_loggerContexts.end())
    {
        if (!it->second.logger)
        {
            it->second.logger =
                std::make_shared<ara::log::Logger>(ara::log::CreateLogger(it->second.ctxId, it->second.ctxDescription));
        }
        return *(it->second.logger);
    }
    else
    {
        if (!g_loggerContexts[CLogger::Context::ALL].logger)
        {
            g_loggerContexts[CLogger::Context::ALL].logger = std::make_shared<ara::log::Logger>(ara::log::CreateLogger(
                g_loggerContexts[CLogger::Context::ALL].ctxId, g_loggerContexts[CLogger::Context::ALL].ctxDescription));
        }
        return *(g_loggerContexts[CLogger::Context::ALL].logger);
    }
}

static std::string get_time_string()
{
    static auto base_time    = std::chrono::steady_clock::now();
    auto        current_time = std::chrono::steady_clock::now();
    auto        duration     = std::chrono::duration_cast<std::chrono::milliseconds>(current_time - base_time);

    auto seconds    = std::chrono::duration_cast<std::chrono::seconds>(current_time.time_since_epoch());
    auto milsecs    = std::chrono::duration_cast<std::chrono::milliseconds>(current_time.time_since_epoch()) % 1000;
    auto time_t_now = std::time_t(seconds.count());

    std::stringstream ss;
    ss << std::put_time(std::localtime(&time_t_now), "%Y-%m-%d %H:%M:%S");
    ss << "." << std::setfill('0') << std::setw(3) << milsecs.count() << " ";
    ss << duration.count() << " ";
    return ss.str();
}

static void log_callback_file(std::ofstream&     f_stream,
                              CLogger::Context   f_context,
                              CLogger::LogLevel  f_level,
                              const std::string& f_message)
{
    std::string prefix = get_time_string();

    // Prepend context and loglevel when redirecting to stdout.
    const std::array<const std::string, 10> contextNames = {
        {"ALL", "CM ", "EH ", "FGM", "OSM", "SM ", "PLG", "CFG", "NMS", "SH"}};
    size_t contextIdx = static_cast<size_t>(f_context);
    if (contextIdx < static_cast<size_t>(contextNames.size()))
    {
        prefix += "[STM] [" + contextNames[contextIdx] + "] ";
    }
    else
    {
        prefix += "[STM] [???] ";
    }

    switch (f_level)
    {
    case CLogger::LogLevel::Fatal:
        prefix += "\033[41mFATAL:   \033[0m";
        break;
    case CLogger::LogLevel::Error:
        prefix += "\033[41mERROR:   \033[0m";
        break;
    case CLogger::LogLevel::Warn:
        prefix += "\033[43mWARNING: \033[0m";
        break;
    case CLogger::LogLevel::Info:
        prefix += "\033[46mINFO:    \033[0m";
        break;
    case CLogger::LogLevel::Debug:
        prefix += "DEBUG:   ";
        break;
    case CLogger::LogLevel::Verbose:
        prefix += "VERBOSE: ";
        break;
    default:
        prefix += "<unknown>: ";
        break;
    }

    {
        // Protect write to f_stream by a mutex.
        static std::mutex           mutex;
        std::lock_guard<std::mutex> guard(mutex);
        f_stream << prefix << f_message << std::endl;
        static_cast<void>(f_stream.flush());
    }
}

/// @brief Callback function to be registered at CLogger.
/// @param f_context        log context
/// @param f_level          log level
/// @param f_message        log message
static void log_callback_aralog(CLogger::Context f_context, CLogger::LogLevel f_level, const std::string& f_message)
{
    ara::log::Logger& logger = get_logger(f_context);

    switch (f_level)
    {
    case CLogger::LogLevel::Fatal:
    {
        logger.LogFatal() << f_message;
    }
    break;
    case CLogger::LogLevel::Error:
    {
        logger.LogError() << f_message;
    }
    break;
    case CLogger::LogLevel::Warn:
    {
        logger.LogWarn() << f_message;
    }
    break;
    case CLogger::LogLevel::Info:
    {
        logger.LogInfo() << f_message;
    }
    break;
    case CLogger::LogLevel::Debug:
    {
        logger.LogDebug() << f_message;
    }
    break;
    case CLogger::LogLevel::Verbose:
    default:  // Just in case we missed a log level.
    {
        logger.LogVerbose() << f_message;
    }
    break;
    }

    log_callback_file(g_stream_logfile, f_context, f_level, f_message);
}

/// @brief Print help message on console.
/// @param f_binaryName     name of the process (argv[0])
static void print_help(const char* f_binaryName)
{
    std::cout << f_binaryName << " : State Management" << std::endl;
    std::cout << "Options:" << std::endl;
    std::cout << "  --disable-logs   Disable all log traces." << std::endl;
    std::cout << "  --stdout         Redirect log traces to stdout instead of ara:log." << std::endl;
    std::cout << "  --help           Show this help." << std::endl;
    std::cout << "  --log-level      <verbose|debug|info|warn|error|fatal|off>" << std::endl;
    std::cout << "                   Specify minimum log level." << std::endl;
}

/// @brief Get log level by string.
/// @param f_str        log level as string
/// @param f_level      [out] parsed log level or undefined
/// @return             true if log level could be parsed.
///                     false if log level could not be parsed
///                     (f_level is undefined in that case).
static bool get_log_level(const char* f_str, CLogger::LogLevel& f_level)
{
    std::string                                     logLevelStr(f_str);
    static std::map<std::string, CLogger::LogLevel> g_logMap = {
        {"verbose", CLogger::LogLevel::Verbose}, {"debug", CLogger::LogLevel::Debug},
        {"info", CLogger::LogLevel::Info},       {"warn", CLogger::LogLevel::Warn},
        {"error", CLogger::LogLevel::Error},     {"fatal", CLogger::LogLevel::Fatal},
        {"off", CLogger::LogLevel::Off}};

    auto success(true);
    auto it = g_logMap.find(logLevelStr);
    if (it != g_logMap.end())
    {
        f_level = it->second;
    }
    else
    {
        success = false;
    }

    return success;
}

static ara::core::Result<ara::core::InstanceSpecifier> create_instance_specifier()
{
    std::string instanceSpecifierPath = STM_EXECUTABLE_SHORT_NAME + "/" + ROOT_SW_COMPONENT_PROTOTYPE_SHORT_NAME + "/" +
                                        SW_COMPONENT_PROTOTYPE_PHM_SHORT_NAME + "/" + "Prototype0";
    auto isRet = ara::core::InstanceSpecifier::Create(ara::core::String(instanceSpecifierPath));
    if (!isRet)
    {
        ara::core::ErrorCode ec = isRet.Error();
        std::cerr << "ara::core::InstanceSpecifier::Create(" << instanceSpecifierPath << ") failed: " << ec.Message()
                  << " [" << ec.SupportData() << "]\n";
    }
    return isRet;
}

static int init_ara_core()
{
    int                     returnCode(EXIT_SUCCESS);
    ara::core::Result<void> rt = ara::core::Initialize();
    if (!rt)
    {
        ara::core::ErrorCode ec = rt.Error();
        std::cerr << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        returnCode = EXIT_FAILURE;
    }

    return returnCode;
}

static int init_log(int f_argc, char** f_argv)
{
    int               returnCode(EXIT_SUCCESS);
    bool              logToStdout = false;
    CLogger::LogLevel minLogLevel = CLogger::LogLevel::Verbose;

    char* envLogStdout = ::getenv("STM_LOG_TO_STDOUT");
    if (envLogStdout != nullptr)
    {
        logToStdout = true;
    }

    char* envMinLogLevel = ::getenv("STM_MIN_LOG_LEVEL");
    if (envMinLogLevel != nullptr)
    {
        CLogger::LogLevel logLevel;

        if (get_log_level(envMinLogLevel, logLevel))
        {
            minLogLevel = logLevel;
        }
        // Simply ignore the value if it was not parse-able.
    }

    char* envDisableLog = ::getenv("STM_DISABLE_LOG");
    if (envDisableLog != nullptr)
    {
        minLogLevel = CLogger::LogLevel::Off;
    }

    while (true)
    {
        int                  logDisabledFlag = 0;
        int                  logToStdoutFlag = 0;
        int                  showHelpFlag    = 0;
        static struct option options[]       = {{"disable-logs", no_argument, &logDisabledFlag, 1},
                                          {"stdout", no_argument, &logToStdoutFlag, 1},
                                          {"help", no_argument, &showHelpFlag, 1},
                                          {"log-level", required_argument, 0, static_cast<int>('l')},
                                          {0, 0, 0, 0}};

        int  optionIndex = 0;
        int  c           = ::getopt_long(f_argc, f_argv, "l:", &options[0], &optionIndex);
        bool printHelp   = false;

        if (-1 == c)
        {
            break;  // All options parsed.
        }

        switch (c)
        {
        case (static_cast<int>('l')):
        {
            printHelp = ((nullptr == optarg) || (!get_log_level(optarg, minLogLevel)));
        }
        break;
        case (static_cast<int>('?')):
        {
            printHelp = true;
        }
        break;
        default:
            break;
        }

        if ((1 == showHelpFlag) || printHelp)
        {
            print_help(f_argv[0]);
            returnCode = EXIT_FAILURE;
            break;
        }

        if (1 == logDisabledFlag)
        {
            minLogLevel = CLogger::LogLevel::Off;
        }

        if (1 == logToStdoutFlag)
        {
            logToStdout = true;
        }
    }

    if ((returnCode == EXIT_SUCCESS) && (CLogger::LogLevel::Off != minLogLevel))
    {
        if (logToStdout)
        {
            CLogger::callback_t callback = std::bind(log_callback_stdout, std::ref(std::cout), std::placeholders::_1,
                                                     std::placeholders::_2, std::placeholders::_3);
            CLogger::Init(callback, minLogLevel);
        }
        else
        {
            CLogger::Init(CLogger::callback_t(log_callback_aralog), minLogLevel);
        }
    }

    return returnCode;
}

static void load_plugins(pluginmanager::CPluginManager& f_pluginManager)
{
#ifdef STM_USES_STATIC_LINKING
    f_pluginManager.loadPluginStatic(std::make_shared<osm::CFsmManagerOsmPlugin>());
    f_pluginManager.loadPluginStatic(std::make_shared<cm::CLookUpDefaultImpl>());
    f_pluginManager.loadPluginStatic(std::make_shared<cm::CFsmExampleComponent>());
    f_pluginManager.loadPluginStatic(std::make_shared<fgm::CFsmMachineFgPlugin>());
    f_pluginManager.loadPluginStatic(std::make_shared<fgm::CFsmDefaultFgPlugin>());
    f_pluginManager.loadPluginStatic(std::make_shared<fgm::CFsmPlatformFgPlugin>());
    f_pluginManager.loadPluginStatic(std::make_shared<eh::CComponentStateRequestPlugin>());
    f_pluginManager.loadPluginStatic(std::make_shared<eh::CComponentStateStatusPlugin>());
    f_pluginManager.loadPluginStatic(std::make_shared<eh::CTriggerOutOsmStatePlugin>());
    f_pluginManager.loadPluginStatic(std::make_shared<eh::CTriggerInternalStatesPlugin>());
    f_pluginManager.loadPluginStatic(std::make_shared<eh::NetworkStatePlugin>());
    f_pluginManager.loadPluginStatic(std::make_shared<eh::CDiagnosticMonitorPlugin>());
    f_pluginManager.loadPluginStatic(std::make_shared<eh::CDiagnosticConversationPlugin>());
    f_pluginManager.loadPluginStatic(std::make_shared<eh::CMachineStateFgPlugin>());
    f_pluginManager.loadPluginStatic(std::make_shared<eh::CDefaultFgPlugin>());
    f_pluginManager.loadPluginStatic(std::make_shared<eh::CPhmReporterPlugin>());
#else
    const char* envPluginsPath = ::getenv("LOAD_STM_PLUGINS_PATH");
    if (envPluginsPath != nullptr)
    {
        LOG_INFO() << "Plugins will be loaded in: " << envPluginsPath << " (LOAD_STM_PLUGINS_PATH)";
        f_pluginManager.load(std::string(envPluginsPath));
    }
    else
    {
        LOG_INFO() << "Plugins will be loaded in: " << pluginmanager::DEFAULT_LOAD_PLUGINS_PATH << " (default)";
        f_pluginManager.load(std::string(pluginmanager::DEFAULT_LOAD_PLUGINS_PATH));
    }
#endif
}

static int deinitialize_ara_core()
{
    int                     returnCode(EXIT_SUCCESS);
    ara::core::Result<void> rt = ara::core::Deinitialize();
    if (!rt.HasValue())
    {
        ara::core::ErrorCode ec = rt.Error();
        std::cerr << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        returnCode = EXIT_FAILURE;
    }

    return returnCode;
}

// RULECHECKER_comment(1,1,check_definition_duplicate,"false positive - see PWI #29943",false)
int main(int argc, char** argv)
{
    int returnCode = init_ara_core();
    if (returnCode != EXIT_SUCCESS)
    {
        return returnCode;
    }

    auto isRet = create_instance_specifier();
    if (!isRet)
    {
        return EXIT_FAILURE;
    }

    returnCode = init_log(argc, argv);
    if (EXIT_SUCCESS != returnCode)
    {
        return returnCode;
    }

    // Scope for all the created objects. This ensures the destruction of all the objects before
    // ara::core::Deinitialize is called and eventually exit of main
    {
        auto                                        instanceSpecifierObj = isRet.Value();
        SupervisedEntity<se0_stm_main::Checkpoints> se0StmMainPrototype0(instanceSpecifierObj);
        se0StmMainPrototype0.ReportCheckpoint(se0_stm_main::Checkpoints::se0_stm_main_start);
        LOG_INFO() << "Report Checkpoint se0_stm_main::Checkpoints::se0_stm_main_start";

        LOG_INFO() << "Instance Specifier metamodel path of se0_stm_main : " << instanceSpecifierObj.ToString().data();
        LOG_INFO() << "rb-stm-aap-state-manager-generic - GIT-HASH:" << bosch::vrte::stm::GitHash();
        LOG_INFO() << "rb-stm-aap-state-manager-project - GIT-HASH:" << _GIT_HASH_; /** \note Log used for QT */

        pluginmanager::CPluginManager pluginManager;
        load_plugins(pluginManager);

        // Initialize the ara::com runtime. This should be done before plugins containing ara::com
        // interfaces are used by the plugin manager
        static_cast<void>(ara::Runtime::GetInstance(std::string("/rb-stm")));

        ecucfg::CConfigManagerProject    ecucfg;
        bool                             isEcuCfgLoaded = ecucfg.reloadEcuCfg();
        persistency::CPersistencyHandler persistency(PER_RPORT_NAME);

        const auto eventLoopTimeout =
            ecucfg.getDuration(ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME, ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE);

        eh::CEventNames                eventnames(g_eventNameMap);
        eh::CEventHandlerProject       eh(pluginManager, ecucfg, eventnames, persistency);
        sh::CSupervisionHandlerProject sh(eh, ecucfg.getAliveReferenceCycle() / ecucfg.getExpectedAliveIndications(),
                                          40, se0StmMainPrototype0, eventLoopTimeout);

        sm::CStartupManagerProject           sm(eh, persistency, "SM", eventLoopTimeout);
        osm::COperationalStateManagerProject osm(eh, pluginManager, ecucfg, "OSM");
        cm::CComponentManagerProject         cm(eh, pluginManager, ecucfg, "CM");
        fgm::CFunctionGroupManagerProject    fgm(eh, pluginManager, ecucfg, "FGM");
        nm::CNetworkManagerProject           nm(eh, ecucfg, "NM");

        eh.registerClient(&sh);  // SH must be registered before all other clients

        eh.registerClient(&sm, sm.getSubsystemName(), true);
        eh.registerClient(&osm, osm.getSubsystemName(), true);
        eh.registerClient(&cm, cm.getSubsystemName(), true);

        // Disabling supervision for FGM (see PWI 41256)
        eh.registerClient(&fgm, fgm.getSubsystemName(), false);
        eh.registerClient(&nm, nm.getSubsystemName(), true);

        // initialise something useful for our application
        // sigterm handler
        s_catch_signals();

        if (eh.run())
        {
            if (isEcuCfgLoaded)
            {
                // "runExternalInterfaces" needs configuration, further invastigation needed
                eh.runExternalInterfaces();
            }
            cm.run();
            fgm.run();
            sm.run();
            osm.run();
            nm.run();
            // Alive supervision is started now via sh.run()
            // Shall be started BEFORE kRunning is reported to ExM
            sh.run();

            for (auto base : pluginManager.getAll(pluginmanager::EServerPlugin::stm, pluginmanager::EPluginType::debug))
            {
                auto baseLocked = base.lock();
                if (baseLocked != nullptr)
                {
                    auto plugin = std::dynamic_pointer_cast<pluginmanager::CIDebugPlugin>(baseLocked);
                    if (plugin)
                    {
                        plugin->run(eh, cm, fgm, nm, osm, sm);
                    }
                    else
                    {
                        LOG_ERROR() << "Could not convert Debug plugin to CIDebugPlugin.";
                    }
                }
            }
            if (isEcuCfgLoaded)
            {
                // Reporting Running State to ExM
                ara::exec::ExecutionClient client;
                auto                       rvRunning = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
                if (false == rvRunning.HasValue())
                {
                    LOG_ERROR() << argv[0] << ": ExecutionState::kRunning FAILED";
                }
                else
                {
                    /** \note Log used for BT */
                    LOG_INFO() << argv[0] << ": ExecutionState::kRunning successfully";
                }
            }
            else
            {
                LOG_ERROR() << argv[0] << ": ExecutionState::kRunning not reported because config cannot be loaded";
            }
            se0StmMainPrototype0.ReportCheckpoint(se0_stm_main::Checkpoints::se0_stm_main_final);
            LOG_INFO() << "Report Checkpoint se0_stm_main::Checkpoints::se0_stm_main_final";
            while (!g_stop)
            {
                std::this_thread::sleep_for(g_mainLoopSleep);
            }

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

    }  // End of scope. All the objects are destroyed and plugins are unloaded.

    if (EXIT_SUCCESS == returnCode)
    {
        LOG_INFO() << argv[0] << " process terminate";
        g_stream_logfile.close();
        returnCode = deinitialize_ara_core();
    }

    return returnCode;
}
