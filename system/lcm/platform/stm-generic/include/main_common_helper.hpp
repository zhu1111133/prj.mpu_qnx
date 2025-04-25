#ifndef STM_GENERIC_INCLUDE_MAIN_COMMON_HELPER_HPP
#define STM_GENERIC_INCLUDE_MAIN_COMMON_HELPER_HPP

#include "log_server.hpp"
#include "version.hpp" //for stm git log

#include "ara/core/initialization.h" //for ara core init
#include "ara/exec/execution_client.h" //for stm report to exm

#include "ecucfg/configmanagerproject.hpp"
#include "ecucfg/specificprojectconfig.hpp"
#include "ifm/interfacemanager.hpp"
#include "pluginmanager/pluginmanager.hpp"

#include "fgm/functiongroupmanagerproject.hpp"

#include "persistency/persistencyhandler.hpp"

#include "AppStateCollector.hpp"

#include "SysModeMgr.hpp"
#ifdef ECU_EP_MASTER
#include "SysModeGetImpl.hpp"
#include "SysModeSetImpl.hpp"
#endif


#include "sm/startupmanager.hpp"
#include "Launcher.hpp"
#include "TriggerOutAppMIf.hpp"
#ifdef HW_PLATFORM_NV
#include "VmStateMgr.hpp"
#endif
#include "pm/IErrorReporter.hpp"
#include "epl/EPLReporter.hpp"
#include "pm/PowerManager.hpp"
#include "pm/CustomResetRequest.hpp"
#include "pm/DiagActiveRequest.hpp"
#include "pm/HeartBeat.hpp"
#include "inc/msg_router/MessageRouter.h"
#include "inc/msg_handler/MsgHandlerEINC.hpp"

#include "ParameterUpdateResult.hpp"
#include "EventHelper.hpp"
#include "EventLoop.hpp"

#include "global_config.hpp"

#include "ecu_state/EcuState_Enum.hpp"

#include <atomic>
#include <chrono>
#include <thread>
#include <csignal>
#include "ara/runtime.h"

#include "ara/phm/supervised_entity.h"
#include "ara/phm/supervised_entities/se0_stm_main.h"
#include "supervisionhandlerproject.hpp"
#ifdef STM_USES_STATIC_LINKING
#include "phmrecoveryactionplugin.hpp"

#include "triggerinout_hlappfgplugin.hpp"
#include "triggeroutpowerstateskeletonplugin.hpp"
#include "fsmsysmodefgplugin.hpp"
#include "fsmhlappfgplugin.hpp"
#include "ecuresetrequestplugin.hpp"
#include "fsmplatformfgplugin.hpp"
#include "fsmmachinefgplugin.hpp"
#include "diag_reset_request_plugin.hpp"
#include "fsmsysmodefgimpl.hpp"
#include "fsmhlappfgimpl.hpp"
#endif

#include "UpdateRequestSkeletonImpl.hpp"

#include "ShutdownTrigger.hpp"

#include "processconfig.hpp"
#include "register_msgids.hpp"
#include "IPCMsgHandleCenter.hpp"

using ara::phm::SupervisedEntity;
using ara::phm::supervised_entities::se0_stm_main::Checkpoints;

namespace Executable
{
static std::atomic<bool> g_stop{false};

static constexpr std::chrono::milliseconds g_mainLoopSleep(1000);

static void s_signal_handler(int32_t signal_value)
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

static void s_catch_signals()
{
    struct sigaction action;
    action.sa_handler = &s_signal_handler;
    action.sa_flags   = 0;

    if (sigemptyset(&action.sa_mask) < 0)
    {
        die("sigemptyset");
    }

    if (sigaction(SIGTERM, &action, nullptr) < 0)
    {
        die("sigaction");
    }
}

static ara::core::Result<ara::core::InstanceSpecifier> create_instance_specifier()
{
    std::string instanceSpecifierPath = stm::STM_EXECUTABLE_SHORT_NAME + "/" + stm::ROOT_SW_COMPONENT_PROTOTYPE_SHORT_NAME + "/" + 
                                        stm::SW_COMPONENT_PROTOTYPE_PHM_SHORT_NAME + "/" + "Prototype0";
    auto isRet = ara::core::InstanceSpecifier::Create(ara::core::String(instanceSpecifierPath));
    if (isRet.HasValue() == false)
    {
        ara::core::ErrorCode ec = isRet.Error();
        std::cerr << "ara::core::InstanceSpecifier::Create(" << instanceSpecifierPath << ") failed: " << ec.Message()
                  << " [" << ec.SupportData() << "]\n";
    }
    return isRet;
}

static void load_plugins(stm::pluginmanager::CPluginManager& f_pluginManager)
{
#ifdef STM_USES_STATIC_LINKING   /*PRQA S 1074 EOF*/
    f_pluginManager.loadPluginStatic(std::make_shared<stm::fgm::CFsmMachineFgPlugin>());
    f_pluginManager.loadPluginStatic(std::make_shared<stm::fgm::CFsmPlatformFgPlugin>());
    f_pluginManager.loadPluginStatic(std::make_shared<stm::fgm::CFsmSysModeFgPlugin>());
    f_pluginManager.loadPluginStatic(std::make_shared<stm::fgm::CFsmHlAppFgPlugin>());
    f_pluginManager.loadPluginStatic(std::make_shared<stm::eh::CEcuResetRequestPlugin>());
    f_pluginManager.loadPluginStatic(std::make_shared<stm::eh::CTriggerOutPowerStatePlugin>());
    f_pluginManager.loadPluginStatic(std::make_shared<stm::eh::CHlAppFgPlugin>());
    f_pluginManager.loadPluginStatic(std::make_shared<stm::eh::CPhmRecoveryActionPlugin>());
    f_pluginManager.loadPluginStatic(std::make_shared<stm::eh::CDiagResetRequestPlugin>());
#else
    const char* const envPluginsPath = ::getenv("LOAD_STM_PLUGINS_PATH");
    if (envPluginsPath != nullptr)
    {
        LOG_INFO << "Plugins will be loaded in: " << envPluginsPath << " (LOAD_STM_PLUGINS_PATH)";
        f_pluginManager.load(std::string(envPluginsPath));
    }
    else
    {
        LOG_INFO << "Plugins will be loaded in: " << pluginmanager::DEFAULT_LOAD_PLUGINS_PATH << " (default)";
        f_pluginManager.load(std::string(pluginmanager::DEFAULT_LOAD_PLUGINS_PATH));
    }
#endif
}

static int32_t init_ara_core()
{
    int32_t                     returnCode(EXIT_SUCCESS);
    ara::core::Result<void> rt = ara::core::Initialize(); 
    if (rt.HasValue() == false)
    {
        ara::core::ErrorCode ec = rt.Error();
        std::cerr << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        returnCode = EXIT_FAILURE;
    }

    return returnCode;
}

static int32_t deinitialize_ara_core()
{
    int32_t                     returnCode(EXIT_SUCCESS);
    ara::core::Result<void> rt = ara::core::Deinitialize();
    if (rt.HasValue() == false)
    {
        ara::core::ErrorCode ec = rt.Error();
        std::cerr << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        returnCode = EXIT_FAILURE;
    }

    return returnCode;
}

}

#endif // STM_GENERIC_INCLUDE_MAIN_COMMON_HELPER_HPP

