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

/// @file      ConfigLoader.cpp
/// @brief     Definition of ConfigLoader
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Christopher Serr

#include "cfgldr/ConfigLoader.hpp"
#include "GenerateId.hpp"
#include "ProcessDataBaseProvider.hpp"
#include "ldr/LoaderConfig.hpp"
#include "log/ILog.hpp"
#include "mfe/ManifestFrontEnd.hpp"
#include "ara/core/string.h"
#include "utils/DaemonMemoryPool.hpp"
#include "utils/PmrTypes.hpp"

namespace exm
{
namespace cfgldr
{

using ldr::Dependency;

ConfigLoader::ConfigLoader(
        cfgldr::IFunctionDependencies& mfe_, cfgldr::IConfigLoaderDriver& cfgDrv, pdbp::IProcessDataBaseProvider& provider_)
        : loader(mfe_), cfgDriver(cfgDrv), provider(provider_)
{
    cfgDriver.UnLoadConfiguration();
    cfgDriver.LoadConfiguration();
    // improve return value handling.
    static_cast<void>(provider.Init()); // SWS_EM_EXT_100101
}

ConfigLoader::~ConfigLoader() = default;

StdReturnType ConfigLoader::Configure()
{
    if (cfgDriver.isOperational())
    {
        // improve return value handling.
        static_cast<void>(provider.CleanProcessDataBase()); // SWS_EM_EXT_100104
        TRY_MSG(ConfigureFuncGroups(), "ConfigureFuncGroups() failed");

        const StdReturnType result = ConfigureProcesses();
        if (StdReturnType::OK != result)
        {
            log::Log(Severity::DEBUG, "ConfigureProcesses() failed");
            return result;
        }
        // improve return value handling.
        static_cast<void>(provider.WriteProcessDataBase()); // SWS_EM_EXT_100102
    }

    return StdReturnType::OK;
}

StdReturnType ConfigLoader::ConfigureFuncGroups()
{
    // coverity[STACK_USE] I have  confirmed that the stack size does not exceed 256 KB, so there's no problem.
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
    IConfigLoaderDriver::FGsArPathList funcGroupArPaths;

    TRY_MSG(cfgDriver.getModeGroupARPaths(funcGroupArPaths),
            "ConfigLoader::ConfigureFuncGroups - Failed getting FunctionGroup AUTOSAR paths");

    // NOTE(Sarmis) this will NOT STOP the function group applications, it will only invalidate the FuncGroup
    // NOTE(Sarmis) check if any function group should be removed
    log::Log(
            Severity::WARN,
            "ConfigLoader::ConfigureFuncGroups - Checking for function groups that have to be removed after reloading the configuration");
    uint32_t size;
    FuncGroupId funcGroupIdList[utils::MAX_FUNC_GROUP];
    // improve return value handling.
    static_cast<void>(loader.GetListOfFuncGroupIds(funcGroupIdList, &size, utils::MAX_FUNC_GROUP));

    for (uint32_t i = 0U; i < size; ++i)
    {
        FuncGroupId id = funcGroupIdList[i];

        fga::FuncGroupArPath arpath;
        // improve return value handling.
        static_cast<void>(loader.GetFuncGroup(id, arpath));

        bool found = false;
        for (auto& funcGroupArPath : funcGroupArPaths)
        {
            if (arpath.Eq(funcGroupArPath))
            {
                found = true;
                break;
            }
        }

        if (!found)
        {
            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("Removing function group %s ", arpath.AsStr()));

            log::Log(Severity::WARN, log_message.AsStr());
            // improve return value handling.
            static_cast<void>(loader.FuncGroup_Remove(arpath.AsStr()));
        }
    }

    for (auto& funcGroupArPath : funcGroupArPaths)
    {
        TRY_MSG(ConfigureFuncGroup(funcGroupArPath), "ConfigureFuncGroup() failed");
    }

    TRY_MSG(RemoveSurplusStates(), "ConfigLoader: Failed to remove states that are not needed anymore.");

    return StdReturnType::OK;
}

StdReturnType ConfigLoader::ConfigureFuncGroup(const IConfigLoaderDriver::AutosarArPath& fgName)
{
    if (fgName.IsEmpty())
    {
        return StdReturnType::GENERAL_ERROR;
    }

    const FuncGroupId funcGroupId = loader.FuncGroup_GetOrCreate(fgName.AsStr());
    if (FuncGroupId::INVALID == funcGroupId)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    // coverity[STACK_USE] I have  confirmed that the stack size does not exceed 256 KB, so there's no problem.
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
    IConfigLoaderDriver::FGSsArPathList funcGroupStateShortNames;

    TRY_MSG(cfgDriver.getModeDeclarationsOfModeGroup(fgName, funcGroupStateShortNames),
            "ConfigLoader::ConfigureFuncGroup - Failed getting FunctionGroupState names");

    for (auto& funcGroupState : funcGroupStateShortNames)
    {
        TRY_MSG(ConfigureFuncGroupState(funcGroupId, funcGroupState), "ConfigureFuncGroupState() failed");
    }

    return StdReturnType::OK;
}

StdReturnType ConfigLoader::ConfigureFuncGroupState(FuncGroupId funcGroupId, const IConfigLoaderDriver::AutosarArPath& fgStateName)
{
    const FuncGroupStateId funcGroupStateId = loader.FuncGroupState_GetOrCreate(fgStateName.AsStr(), funcGroupId);
    if (FuncGroupStateId::INVALID == funcGroupStateId)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    IConfigLoaderDriver::AutosarArPath arpath;

    IConfigLoaderDriver::AutosarArPath funcGroupName;

    TRY_MSG(loader.GetFuncGroup(funcGroupId, funcGroupName), "ConfigLoader::ConfigureFuncGroupState() - GetFuncGroup failed");

    TRY_MSG(cfgDriver.getModeDeclarationArPath(funcGroupName, fgStateName, arpath),
            "ConfigLoader::ConfigureFuncGroupState() - getModeDeclarationArPath failed");

    if (generateId::GenerateId(static_cast<int16_t>(funcGroupId), static_cast<int16_t>(funcGroupStateId)) == -1)
    {
        log::Log(Severity::ERROR, "ConfigureFuncGroupState() - GenerateId() failed");
        return StdReturnType::GENERAL_ERROR;
    }

    // improve return value handling.
    static_cast<void>(provider.AppendFuncGroupStateWithId(
            utils::PmrString{arpath.AsStr(), utils::DaemonMemoryPool::get().get_memory_resource()},
            generateId::GenerateId(static_cast<int16_t>(funcGroupId), static_cast<int16_t>(funcGroupStateId))));

    return StdReturnType::OK;
}

StdReturnType ConfigLoader::ConfigureProcesses()
{
    // coverity[STACK_USE] I have  confirmed that the stack size does not exceed 256 KB, so there's no problem.
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
    IConfigLoaderDriver::ShortNames processNames;

    TRY_MSG(cfgDriver.getProcessShortnames(processNames), "ConfigLoader::ConfigureProcesses - Failed to get Processes");

    utils::vector<bool, IConfigLoaderDriver::SHORTNAME_LIST_MAX_SIZE> needsToBeConfigured;

    // NOTE(Sarmis) this does NOT STOP the application, it will only remove it from internal storage
    // NOTE(Sarmis) unregisted apps that are no longer in ecucfg
    log::Log(
            Severity::WARN,
            "ConfigLoader::ConfigureProcesses - Checking for processes that have to be removed after reloading the configuration");
    AppInstIds appList;
    // improve return value handling.
    static_cast<void>(loader.GetFullListOfApps(appList));
    for (auto& alreadyInstalledProcess : appList)
    {
        ldr::InstanceIf* instanceif = loader.GetAppInstanceById(static_cast<ldr::id_t>(alreadyInstalledProcess));
        ldr::Instance* instance = static_cast<ldr::Instance*>(instanceif);

        bool found = false;
        for (auto& process : processNames)
        {
            if (process.Eq(instance->get_instance_name()))
            {
                found = true;
            }
        }

        if (!found)
        {
            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("Removing process %s ", instance->get_instance_name()));

            log::Log(Severity::WARN, log_message.AsStr());

            fga::FuncGroupArPath fgname;
            StdReturnType status = loader.GetFuncGroup(instance->GetRegisteredFuncGroup(), fgname);
            if (status == StdReturnType::INVALID_ARGUMENTS)
            {
                log::Log(Severity::ERROR, "Could not get function group");
                return StdReturnType::GENERAL_ERROR;
            }
            else if (status != StdReturnType::OK)
            {
                // this fg was invalidated before, no need to uninstall
                continue;
            }
            // improve return value handling.
            static_cast<void>(loader.unregisterInstance(instance));
        }
    }
    //

    for (auto& process : processNames)
    {
        (void)needsToBeConfigured.try_push_back(false); // vector is same size as max no. of processes

        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("CreateProcess() failed for Process: %s", process.AsStr()));

        TRY_MSG(CreateProcess(process, needsToBeConfigured.back()), log_message.AsStr());
    }

    uint32_t i = 0U;
    for (auto& process : processNames)
    {
        if (needsToBeConfigured[i])
        {
            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("ConfigureProcessStartup() failed for Process %s", process.AsStr()));

            const StdReturnType result = ConfigureProcessStartup(process);
            if (StdReturnType::OK != result)
            {
                log::Log(Severity::DEBUG, log_message.AsStr());
                return result;
            }
        }
        i++;
    }

    return StdReturnType::OK;
}

/* RULECHECKER_comment(4, 1, check_max_instructions, "Not so difficult to read the codes now. We will reduce number of instructions
 * after refactoring.", true) */
/* RULECHECKER_comment(2, 1, check_max_cyclomatic_complexity, "Not so difficult to read the codes now. We will reduce cyclomatic complexity
 * after refactoring.", true) */
StdReturnType ConfigLoader::CreateProcess(const IConfigLoaderDriver::ShortName& pName, bool& needsToBeConfigured)
{
    ldr::InstanceIf* instance = loader.GetAppInstanceByName(pName.AsStr());

    if (nullptr != instance)
    {
        exm::log::MessageString log_message;
        static_cast<void>(
                log_message.TryPrintIntoAsFarAsPossible("Process '%s' was already existing - checking for new states", pName.AsStr()));

        log::Log(Severity::WARN, log_message.AsStr());

        // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
        ProcessConfig pConfig;
        TRY_MSG(cfgDriver.getProcessConfig(pName, pConfig), "ConfigLoader::CreateProcess() - Failed to get ProcessConfig");

        // NOTE(Sarmis) for now, we will only reconfigure the states
        // only if there is a new state in which the app is registered in
        // thats why we don't just use "needsToBeConfigured"
        // alternative would be setting flags to what configurations to parse
        // coverity[STACK_USE] I have  confirmed that the stack size does not exceed 256 KB, so there's no problem.
        // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
        IConfigLoaderDriver::ShortNames startupCfgNames;
        TRY_MSG(cfgDriver.getStartupConfigShortnamesOfProcess(pName, startupCfgNames),
                "ConfigLoader::CreateProcess - Failed to get Process StartupConfigs");

        if (startupCfgNames.empty())
        {
            exm::log::MessageString logMessageNoStartupConfig;
            static_cast<void>(logMessageNoStartupConfig.TryPrintIntoAsFarAsPossible(
                    "ConfigLoader: No startup config configured for Process '%s', skipping it.", pName.AsStr()));

            log::Log(Severity::WARN, logMessageNoStartupConfig.AsStr());
            return StdReturnType::OK;
        }
        TRY_MSG(cfgDriver.getStartupConfigTerminationBehavior(pName, startupCfgNames.front(), pConfig),
                "Failed to get termination behavior ");

        const int32_t registerResult = loader.reloadregisterInstance(instance, pName.AsStr(), pConfig.exeArPath.AsStr());
        if (registerResult < 0)
        {
            log::Log(Severity::ERROR, "CreateProcess(), failed to clear register instance");
            return StdReturnType::GENERAL_ERROR;
        }

        // If the process already exists, we don't need to create or configure
        // it anymore.
        needsToBeConfigured = true;

        TRY_MSG(ConfigureProcess(*instance, pConfig), "ConfigLoader::CreateProcess() - ConfigureProcess() failed");

        static_cast<void>(ConfigureProcessFCAffiliation(*instance, pConfig));

        // even if the process is already existing we need to add it again in the ProcessDataBase after a reload
        if (pConfig.reportsProcessState)
        {
            IConfigLoaderDriver::AutosarArPath arpath;

            TRY_MSG(cfgDriver.getProcessArPath(pName, arpath), "ConfigLoader::CreateProcess() - getProcessArPath failed");

            // improve return value handling.
            static_cast<void>(provider.AppendProcessWithId(
                    utils::PmrString{arpath.AsStr(), utils::DaemonMemoryPool::get().get_memory_resource()},
                    loader.GetAppIDByName(pName.AsStr())));
        }
        return StdReturnType::OK;
    }

    ProcessConfig pConfig;
    TRY_MSG(cfgDriver.getProcessConfig(pName, pConfig), "ConfigLoader::CreateProcess() - Failed to get ProcessConfig");

    // coverity[STACK_USE] I have  confirmed that the stack size does not exceed 256 KB, so there's no problem.
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
    IConfigLoaderDriver::ShortNames startupCfgNames;
    TRY_MSG(cfgDriver.getStartupConfigShortnamesOfProcess(pName, startupCfgNames),
            "ConfigLoader::CreateProcess - Failed to get Process StartupConfigs");

    if (startupCfgNames.empty())
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "ConfigLoader: No startup config configured for Process '%s', skipping it.", pName.AsStr()));

        log::Log(Severity::WARN, log_message.AsStr());
        return StdReturnType::OK;
    }
    TRY_MSG(cfgDriver.getStartupConfigTerminationBehavior(pName, startupCfgNames.front(), pConfig), "Failed to get termination behavior ");

    instance = loader.getNewInstance(pName.AsStr(), pConfig.exeArPath.AsStr());

    if (nullptr == instance)
    {
        log::Log(Severity::ERROR, "ConfigLoader::CreateProcess() - Failed to get new instance");
        return StdReturnType::GENERAL_ERROR;
    }

    needsToBeConfigured = true;

    TRY_MSG(ConfigureProcess(*instance, pConfig), "ConfigLoader::CreateProcess() - ConfigureProcess() failed");

    static_cast<void>(ConfigureProcessFCAffiliation(*instance, pConfig));

    if (pConfig.reportsProcessState)
    {
        IConfigLoaderDriver::AutosarArPath arpath;

        TRY_MSG(cfgDriver.getProcessArPath(pName, arpath), "ConfigLoader::CreateProcess() - getProcessArPath failed");

        // improve return value handling.
        static_cast<void>(provider.AppendProcessWithId(
                utils::PmrString{arpath.AsStr(), utils::DaemonMemoryPool::get().get_memory_resource()},
                loader.GetAppIDByName(pName.AsStr())));
    }

    ldr::Instance* pinstance = static_cast<ldr::Instance*>(instance);
    cfgldr::IConfigLoaderDriver::ShortName noneName;
    // improve return value handling.
    static_cast<void>(noneName.TrySetNonEmptyStr("STARTUP_CONFIGURATION_NONE"));
    // improve return value handling.
    static_cast<void>(pinstance->SetCurrentStartupConfiguration(noneName));

    return StdReturnType::OK;
}

StdReturnType ConfigLoader::ConfigureProcess(ldr::InstanceIf& instance, ProcessConfig& pConfig)
{
    instance.setCredentials(pConfig.uid, pConfig.gid);

    for (const gid_t sgid : pConfig.sgids)
    {
        TRY_MSG(instance.pushSupplementaryGroup(sgid), "ConfigureProcess() - Failed to push sgroup id");
    }

    if (!pConfig.secPolTypeName.IsEmpty())
    {
        TRY_MSG(instance.set_qnx_secpol_type(pConfig.secPolTypeName.AsStr()), "ConfigureProcess() - Failed to set SecPol Type");
    }

    if (0U != pConfig.coreMask)
    {
        TRY_MSG(instance.instattr.set_cpumask(pConfig.coreMask), "ConfigureProcess() - Not possible to set the coremask");
    }

    if (pConfig.isOneShot)
    {
        instance.setOneShot();
    }

    instance.reportsProcessState(pConfig.reportsProcessState);

    return StdReturnType::OK;
}

StdReturnType ConfigLoader::ConfigureProcessFCAffiliation(ldr::InstanceIf& instance, const ProcessConfig& pConfig)
{
    if (pConfig.processFCAffiliation.Eq("PLATFORM_HEALTH_MANAGEMENT"))
    {
        instance.setRoleAsPHM();
        log::Log(Severity::INFO, "ConfigLoader: Process is PHM");
    }
    else if (pConfig.processFCAffiliation.Eq("STATE_MANAGEMENT"))
    {
        instance.setRoleAsSM();
        log::Log(Severity::INFO, "ConfigLoader: Process is STM");
    }
    else
    {
        // process is a normal process => not phm/stm
    }

    return StdReturnType::OK;
}

/* RULECHECKER_comment(4, 1, check_max_instructions, "Not so difficult to read the codes now. We will reduce number of instructions
 * after refactoring.", true) */
/* RULECHECKER_comment(2, 1, check_max_cyclomatic_complexity, "Not so difficult to read the codes now. We will reduce cyclomatic complexity
 * after refactoring.", true) */
StdReturnType ConfigLoader::ConfigureProcessStartup(const IConfigLoaderDriver::ShortName& pName)
{
    ldr::InstanceIf* const instance = loader.GetAppInstanceByName(pName.AsStr());

    if (nullptr == instance)
    {
        log::Log(Severity::ERROR, "ConfigureProcessStartup(), no instance found.");
        return StdReturnType::GENERAL_ERROR;
    }

    ldr::Instance* pinstance = static_cast<ldr::Instance*>(instance);

    // coverity[STACK_USE] I have  confirmed that the stack size does not exceed 256 KB, so there's no problem.
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
    IConfigLoaderDriver::ShortNames startupCfgNames;
    TRY_MSG(cfgDriver.getStartupConfigShortnamesOfProcess(pName, startupCfgNames),
            "ConfigLoader::CreateProcess - Failed to get Process StartupConfigs");

    if (startupCfgNames.empty())
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "ConfigLoader: No startup config configured for Process '%s', skipping it.", pName.AsStr()));
        log::Log(Severity::WARN, log_message.AsStr());
        return StdReturnType::OK;
    }
    // We assume there is only ever a single startup config.
    else if (startupCfgNames.size() > 1U)
    {
        log::Log(
                Severity::WARN,
                "ConfigLoader: More than one startup config received. "
                "Currently only one startup config is supported, taking the first one.");
    }

    for (auto sName : startupCfgNames)
    {
        // coverity[STACK_USE] I have  confirmed that the stack size does not exceed 256 KB, so there's no problem.
        // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
        IConfigLoaderDriver::FGDependencies fgDeps;
        TRY_MSG(cfgDriver.getStartupConfigModeDependencies(pName.AsStr(), sName.AsStr(), fgDeps),
                "ConfigLoader::ConfigureProcessStartup - Failed to get Process Startup States");

        // coverity[STACK_USE] I have  confirmed that the stack size does not exceed 256 KB, so there's no problem.
        // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
        IConfigLoaderDriver::PStartupConfiguration configuration;
        configuration.configurationName = sName;

        // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
        for (auto dep : fgDeps)
        {
            IConfigLoaderDriver::AutosarArPath state = dep.functionGroupState;

            const FuncGroupId funcGroupId = loader.GetFuncGroupId(dep.functionGroup.AsStr());
            if (FuncGroupId::INVALID == funcGroupId)
            {
                log::Log(Severity::ERROR, "ConfigureProcessStartup() GetFuncGroupId failed");
                return StdReturnType::GENERAL_ERROR;
            }

            const FuncGroupStateId funcGroupStateId = loader.GetFuncGroupStateId(funcGroupId, state.AsStr());
            if (FuncGroupStateId::INVALID == funcGroupStateId)
            {
                log::Log(Severity::ERROR, "ConfigureProcessStartup() GetFuncGroupStateId failed");
                return StdReturnType::GENERAL_ERROR;
            }

// clang-format off
            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ANNOTATION <UT cannot cover true state as utils::vector::try_push_back is an external functionality and cannot be forced to fail. Uncovered route is reviewed to match the method design.>
            #    pragma CTC SKIP
            #endif

            TRY_MSG(configuration.statesId.try_push_back(funcGroupStateId),
                    "ConfigLoader::ConfigureProcessStartup - Failed to append new statesId in configuration");

            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ENDSKIP
            #endif
            // clang-format on
        }

        // improve return value handling.
        StdReturnType result = pinstance->AddStartupConfiguration(configuration);
        if (StdReturnType::OK != result)
        {
            log::Log(Severity::ERROR, "ConfigureProcessStartup() AddStartupConfiguration failed");
            return result;
        }
    }

    uint32_t numberOfRestartAttempts = 0U;
    StdReturnType status = cfgDriver.getNumberOfRestartAttempts(pName, numberOfRestartAttempts);
    if (status != StdReturnType::OK)
    {
        log::Log(Severity::WARN, "ConfigureProcessStartup() - no number of restart attempts was set, will default to 0");
    }
    pinstance->SetNumberOfRestartAttempts(numberOfRestartAttempts);

    StdReturnType result = ConfigureProcessStartup(*instance, pName, startupCfgNames.front());
    if (StdReturnType::OK != result)
    {
        log::Log(Severity::DEBUG, "ConfigureProcessStartup() failed");
        return result;
    }

    for (auto sName : startupCfgNames)
    {
        result = ConfigureProcessStates(*instance, pName, sName);
        if (StdReturnType::OK != result)
        {
            log::Log(Severity::WARN, "ConfigureProcessStartup(), failed to configure process states");
            break;
        }
    }

    const int32_t registerResult = loader.registerInstance(instance);
    if (registerResult < 0)
    {
        log::Log(Severity::ERROR, "ConfigureProcessStartup(), failed to register instance");
        return StdReturnType::GENERAL_ERROR;
    }

    if (pinstance->IsAssignedMoreThanOneFg())
    {
        // Even if ConfigureProcessStates() fails, when the process is assigned to more than one FG,
        // ConfigureProcessStartup() returns OK to allow config loading to succeed and fail during SetState.
        result = StdReturnType::OK;
        AddFuncGroupStatesToLoader(instance, pName, startupCfgNames);
    }
    return result;
}

StdReturnType ConfigLoader::ConfigureProcessStartup(
        ldr::InstanceIf& instance, const IConfigLoaderDriver::ShortName& pName, const IConfigLoaderDriver::ShortName& sName)
{
    TRY_MSG(ConfigureProcessDependencies(instance, pName, sName), "ConfigureProcessDependencies(), failed");
    return StdReturnType::OK;
}

StdReturnType ConfigLoader::ConfigureProcessDependencies(
        ldr::InstanceIf& instance, const IConfigLoaderDriver::ShortName& pName, const IConfigLoaderDriver::ShortName& sName)
{
    IConfigLoaderDriver::Dependencies deps;
    TRY_MSG(cfgDriver.getStartupConfigExecutionDependencies(pName.AsStr(), sName.AsStr(), deps),
            "ConfigLoader::ConfigureProcessDependencies - Failed to get Process Dependencies");

    for (auto& dep : deps)
    {
        ldr::InstanceIf* dependency = loader.GetAppInstanceByName(dep.Process.AsStr());
        if (nullptr == dependency)
        {
            log::Log(Severity::ERROR, "Dependency does not exist");
            return StdReturnType::GENERAL_ERROR;
        }

        // We disallow duplicated dependencies. We consider them an error due to
        // misconfiguration.
        if (instance.does_dependency_exist(dependency))
        {
            log::Log(Severity::ERROR, "Duplicated dependency");
            return StdReturnType::GENERAL_ERROR;
        }

        const int8_t addDependencyResult = instance.add_dependency(dependency, dep.type);
        if (addDependencyResult < 0)
        {
            log::Log(Severity::ERROR, "Dependency could not be added");
            return StdReturnType::GENERAL_ERROR;
        }
    }

    return StdReturnType::OK;
}

StdReturnType ConfigLoader::IsStateNameInConfigurationFuncGroup(
        IConfigLoaderDriver::AutosarArPath& funcGroupStateName, IConfigLoaderDriver::AutosarArPath& funcGroup, bool& found)
{
    found = false;

    // coverity[STACK_USE] I have  confirmed that the stack size does not exceed 256 KB, so there's no problem.
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
    IConfigLoaderDriver::FGSsArPathList funcGroupStateArPaths;
    TRY_MSG(cfgDriver.getModeDeclarationsOfModeGroup(funcGroup, funcGroupStateArPaths),
            "ConfigLoader::IsStateNameInFuncGroups - Failed getting FunctionGroupState names");

    for (auto path : funcGroupStateArPaths)
    {
        if (path.Eq(funcGroupStateName))
        {
            found = true;
            break;
        }
    }
    return StdReturnType::OK;
}

/* RULECHECKER_comment(4, 1, check_max_cyclomatic_complexity, "Not so difficult to read the codes now. We will reduce cyclomatic complexity
 * after refactoring.", true) */
/* RULECHECKER_comment(2, 1, check_max_control_nesting_depth, "Not so difficult to read the codes now. We will reduce nesting depth after
 * refactoring.", true) */
StdReturnType ConfigLoader::RemoveSurplusStates()
{
    FuncGroupId fgGroupStorageIds[utils::MAX_FUNC_GROUP];
    uint32_t fgGroupStorageIdsSize;

    TRY_MSG(loader.GetListOfFuncGroupIds(fgGroupStorageIds, &fgGroupStorageIdsSize, utils::MAX_FUNC_GROUP),
            "RemoveSurplusStates - Cannot get list of funcgroup ids");
    for (uint32_t i = 0U; i < fgGroupStorageIdsSize; ++i)
    {
        FuncGroupId fgId = fgGroupStorageIds[i];

        fga::FuncGroupArPath fgName;
        // NOTE(Sarmis) in case the name cannot be gathered this
        // might be an invalidated past function group
        // so just skip it.
        StdReturnType status = loader.GetFuncGroup(fgId, fgName);
        if (status == StdReturnType::INVALID_ARGUMENTS)
        {
            log::Log(Severity::ERROR, "Could not get function group for state removal");
            return StdReturnType::GENERAL_ERROR;
        }
        else if (status != StdReturnType::OK)
        {
            continue;
        }

        FuncGroupStateId fgGroupStateStorageIds[utils::MAX_FUNC_GROUP_STATE_PER_FG];
        uint32_t fgGroupStateStorageIdsSize;

        TRY_MSG(loader.GetListOfFuncGroupStateIds(
                        fgId, fgGroupStateStorageIds, &fgGroupStateStorageIdsSize, utils::MAX_FUNC_GROUP_STATE_PER_FG),
                "RemoveSurplusStates - Could not get list of states");

        for (uint32_t ii = 0U; ii < fgGroupStateStorageIdsSize; ++ii)
        {
            FuncGroupStateId fgStateId = fgGroupStateStorageIds[ii];
            // skip off state
            if (fgStateId == FuncGroupStateId::OFF)
            {
                continue;
            }

            fga::FuncGroupStateArPath fgStateName;
            TRY_MSG(loader.GetFuncGroupState(fgId, fgStateId, fgStateName), "RemoveSurplusStates - Cannot get function group state name");

            bool found = false;
            // improve return value handling.
            static_cast<void>(IsStateNameInConfigurationFuncGroup(fgStateName, fgName, found));
            if (!found)
            {
                exm::log::MessageString log_message;
                static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                        "State %s ::%s must be removed, since its no longer in the configuration file.",
                        fgName.AsStr(),
                        fgStateName.AsStr()));

                log::Log(Severity::WARN, log_message.AsStr());

                TRY_MSG(loader.UnlinkApplicationsFromState(fgId, fgStateId),
                        "RemoveSurplusStates - Could not unlink applications from state");
                TRY_MSG(loader.FuncGroupState_Remove(fgStateName.AsStr(), fgId), "Cannot remove state.");
            }
        }
    }

    return StdReturnType::OK;
}

StdReturnType ConfigLoader::ConfigureProcessStates(
        ldr::InstanceIf& instance, const IConfigLoaderDriver::ShortName& pName, const IConfigLoaderDriver::ShortName& sName)
{
    // coverity[STACK_USE] I have  confirmed that the stack size does not exceed 256 KB, so there's no problem.
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
    IConfigLoaderDriver::FGDependencies fgDeps;
    TRY_MSG(cfgDriver.getStartupConfigModeDependencies(pName.AsStr(), sName.AsStr(), fgDeps),
            "ConfigLoader::ConfigureProcessStates - Failed to get Process Startup States");

    // We get pairs of (function group name, function group state name).

    for (auto& fgDep : fgDeps)
    {
        const FuncGroupId funcGroupId = loader.GetFuncGroupId(fgDep.functionGroup.AsStr());
        if (FuncGroupId::INVALID == funcGroupId)
        {
            return StdReturnType::GENERAL_ERROR;
        }

        const FuncGroupStateId funcGroupStateId = loader.GetFuncGroupStateId(funcGroupId, fgDep.functionGroupState.AsStr());
        if (FuncGroupStateId::INVALID == funcGroupStateId)
        {
            return StdReturnType::GENERAL_ERROR;
        }

        const int32_t result = instance.AddToFunctionGroupState(funcGroupId, funcGroupStateId);
        if (result < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
    }

    return StdReturnType::OK;
}

void ConfigLoader::AddFuncGroupStatesToLoader(
        ldr::InstanceIf* f_pInstance,
        const IConfigLoaderDriver::ShortName& f_rProcName,
        IConfigLoaderDriver::ShortNames& f_rStartupCfgNames)
{
    for (auto sName : f_rStartupCfgNames)
    {
        // coverity[STACK_USE] I have  confirmed that the stack size does not exceed 256 KB, so there's no problem.
        // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
        IConfigLoaderDriver::FGDependencies fgDeps;
        if (StdReturnType::OK != cfgDriver.getStartupConfigModeDependencies(f_rProcName.AsStr(), sName.AsStr(), fgDeps))
        {
            log::Log(Severity::WARN, "AddFuncGroupStatesToLoader() - Failed to get Process Startup States");
            continue;
        }

        for (auto& fgDep : fgDeps)
        {
            const FuncGroupId funcGroupId = loader.GetFuncGroupId(fgDep.functionGroup.AsStr());
            if (FuncGroupId::INVALID == funcGroupId)
            {
                log::Log(Severity::WARN, "AddFuncGroupStatesToLoader() - failed to get function group id");
                continue;
            }

            const FuncGroupStateId funcGroupStateId = loader.GetFuncGroupStateId(funcGroupId, fgDep.functionGroupState.AsStr());
            if (FuncGroupStateId::INVALID == funcGroupStateId)
            {
                log::Log(Severity::WARN, "AddFuncGroupStatesToLoader() - failed to get function group state id");
                continue;
            }

            log::FunGroupLog(Severity::INFO, funcGroupId, funcGroupStateId, "AddFuncGroupStatesToLoader(), assigned to more than one FG.");

            const int32_t result = loader.AddFuncGroupState(f_pInstance, funcGroupId, funcGroupStateId);
            if (result < 0)
            {
                log::Log(Severity::WARN, "AddFuncGroupStatesToLoader() - failed to add function group state id");
                continue;
            }
        }
    }
}

} // namespace cfgldr
} // namespace exm
