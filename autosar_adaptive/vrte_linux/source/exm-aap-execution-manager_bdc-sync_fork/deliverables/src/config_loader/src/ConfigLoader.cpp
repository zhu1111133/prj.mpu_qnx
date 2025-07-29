//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      ConfigLoader.cpp
/// @brief     Definition of ConfigLoader
/// @copyright Robert Bosch GmbH  2018
/// @author    Christopher Serr

#include "cfgldr/ConfigLoader.hpp"
#include "GenerateId.hpp"
#include "ProcessDataBaseProvider.hpp"
#include "ldr/LoaderConfig.hpp"
#include "mfe/ManifestFrontEnd.hpp"
namespace exm
{
namespace cfgldr
{

using ldr::Dependency;

ConfigLoader::ConfigLoader(cfgldr::IFunctionDependencies& mfe_, cfgldr::IConfigLoaderDriver& cfgDrv, pdbp::IProcessDataBaseProvider& provider_)
    : loader(mfe_), cfgDriver(cfgDrv), provider(provider_)
{
    cfgDriver.UnLoadConfiguration();
    cfgDriver.LoadConfiguration();
    // improve return value handling.
    static_cast<void>(provider.Init()); // SWS_EM_EXT_100101
}

ConfigLoader::~ConfigLoader() { }

StdReturnType ConfigLoader::Configure()
{
    if (cfgDriver.isOperational())
    {
        // improve return value handling.
        static_cast<void>(provider.CleanProcessDataBase()); // SWS_EM_EXT_100104
        TRY_MSG(ConfigureFuncGroups(), "ConfigureFuncGroups() failed");
        TRY_MSG(ConfigureProcesses(), "ConfigureProcesses() failed");
        // improve return value handling.
        static_cast<void>(provider.WriteProcessDataBase()); // SWS_EM_EXT_100102
    }

    return StdReturnType::OK;
}

StdReturnType ConfigLoader::ConfigureFuncGroups()
{
    IConfigLoaderDriver::ShortNames funcGroupShortNames;

    TRY_MSG(cfgDriver.getModeGroupShortnames(funcGroupShortNames), "ConfigLoader::ConfigureFuncGroups - Failed getting FunctionGroup names");

    // NOTE(Sarmis) this will NOT STOP the function group applications, it will only invalidate the FuncGroup
    // NOTE(Sarmis) check if any function group should be removed
    log::Log(Severity::WARN, "Checking for function groups that have to be removed");
    uint32_t size;
    FuncGroupId funcGroupIdList[utils::MAX_FUNC_GROUP];
    // improve return value handling.
    static_cast<void>(loader.GetListOfFuncGroupIds(funcGroupIdList, &size, utils::MAX_FUNC_GROUP));

    for (uint32_t i = 0; i < size; ++i)
    {
        FuncGroupId id = funcGroupIdList[i];

        fga::FuncGroupName name;
        // improve return value handling.
        static_cast<void>(loader.GetFuncGroup(id, name));

        bool found = false;
        for (auto& funcGroupShortName : funcGroupShortNames)
        {
            if (name.Eq(funcGroupShortName))
            {
                found = true;
                break;
            }
        }

        if (!found)
        {
            log::Log(Severity::WARN, "Removing function group %s", name.AsStr());
            // improve return value handling.
            static_cast<void>(loader.FuncGroup_Remove(name.AsStr()));
        }
    }
    //

    for (auto& funcGroupShortName : funcGroupShortNames)
    {
        TRY_MSG(ConfigureFuncGroup(funcGroupShortName), "ConfigureFuncGroup() failed");
    }

    TRY_MSG(RemoveSurplusStates(), "ConfigLoader: Failed to remove states that are not needed anymore.");

    return StdReturnType::OK;
}

StdReturnType ConfigLoader::ConfigureFuncGroup(const IConfigLoaderDriver::ShortName& fgName)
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

    IConfigLoaderDriver::ShortNames funcGroupStateShortNames;

    TRY_MSG(cfgDriver.getModeDeclarationsOfModeGroup(fgName, funcGroupStateShortNames), "ConfigLoader::ConfigureFuncGroup - Failed getting FunctionGroupState names");

    for (auto& funcGroupState : funcGroupStateShortNames)
    {
        TRY_MSG(ConfigureFuncGroupState(funcGroupId, funcGroupState), "ConfigureFuncGroupState() failed");
    }

    return StdReturnType::OK;
}

StdReturnType ConfigLoader::ConfigureFuncGroupState(FuncGroupId funcGroupId, const IConfigLoaderDriver::ShortName& fgStateName)
{
    const FuncGroupStateId funcGroupStateId = loader.FuncGroupState_GetOrCreate(fgStateName.AsStr(), funcGroupId);
    if (FuncGroupStateId::INVALID == funcGroupStateId)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    IConfigLoaderDriver::ShortName arpath;

    IConfigLoaderDriver::ShortName funcGroupName;

    TRY_MSG(loader.GetFuncGroup(funcGroupId, funcGroupName), "ConfigLoader::ConfigureFuncGroupState() - GetFuncGroup failed");

    TRY_MSG(cfgDriver.getModeDeclarationArPath(funcGroupName, fgStateName, arpath), "ConfigLoader::ConfigureFuncGroupState() - getModeDeclarationArPath failed");
    // improve return value handling.
    static_cast<void>(provider.AppendFuncGroupStateWithId(arpath.AsStr(), generateId::GenerateId(static_cast<int16_t>(funcGroupId), static_cast<int16_t>(funcGroupStateId))));

    return StdReturnType::OK;
}

StdReturnType ConfigLoader::ConfigureProcesses()
{
    IConfigLoaderDriver::ShortNames processNames;

    TRY_MSG(cfgDriver.getProcessShortnames(processNames), "ConfigLoader::ConfigureProcesses - Failed to get Processes");

    utils::vector<bool, IConfigLoaderDriver::SHORTNAME_LIST_MAX_SIZE> needsToBeConfigured;

    // NOTE(Sarmis) this does NOT STOP the application, it will only remove it from internal storage
    // NOTE(Sarmis) unregisted apps that are no longer in ecucfg
    log::Log(Severity::WARN, "Checking for processes that have to be removed");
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
            log::Log(Severity::WARN, "Removing process %s", instance->get_instance_name());

            fga::FuncGroupName fgname;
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
        TRY_MSG(CreateProcess(process, needsToBeConfigured.back()), "CreateProcess() failed for Process: %s", process.AsStr());
    }

    uint32_t i = 0U;
    for (auto& process : processNames)
    {
        if (needsToBeConfigured[i])
        {
            TRY_MSG(ConfigureProcessStartup(process), "ConfigureProcessStartup() failed for Process: %s", process.AsStr());
        }
        i++;
    }

    return StdReturnType::OK;
}

StdReturnType ConfigLoader::CreateProcess(const IConfigLoaderDriver::ShortName& pName, bool& needsToBeConfigured)
{
    ldr::InstanceIf* instance = loader.GetAppInstanceByName(pName.AsStr());

    if (nullptr != instance)
    {
        log::Log(Severity::WARN, "Process '%s' was already existing - checking for new states", pName.AsStr());

        // NOTE(Sarmis) for now, we will only reconfigure the states
        // only if there is a new state in which the app is registered in
        // thats why we don't just use "needsToBeConfigured"
        // alternative would be setting flags to what configurations to parse
        IConfigLoaderDriver::ShortNames startupCfgNames;
        TRY_MSG(cfgDriver.getStartupConfigShortnamesOfProcess(pName, startupCfgNames), "ConfigLoader::CreateProcess - Failed to get Process StartupConfigs");

        if (startupCfgNames.empty())
        {
            log::Log(Severity::WARN, "ConfigLoader: No startup config configured for Process '%s', skipping it.", pName.AsStr());
            return StdReturnType::OK;
        }

        TRY_MSG(ConfigureProcessStates(*instance, pName, startupCfgNames.front()), "ConfigureProcessStates(), failed");
        //

        // If the process already exists, we don't need to create or configure
        // it anymore.
        needsToBeConfigured = false;

        // even if the process is already existing we need to add it again in the ProcessDataBase after a reload
        IConfigLoaderDriver::ShortName arpath;
        TRY_MSG(cfgDriver.getProcessArPath(pName, arpath), "ConfigLoader::CreateProcess() - getProcessArPath failed");

        // improve return value handling.
        static_cast<void>(provider.AppendProcessWithId(arpath.AsStr(), loader.GetAppIDByName(pName.AsStr())));
        return StdReturnType::OK;
    }

    ProcessConfig pConfig;
    TRY_MSG(cfgDriver.getProcessConfig(pName, pConfig), "ConfigLoader::CreateProcess() - Failed to get ProcessConfig");

    IConfigLoaderDriver::ShortNames startupCfgNames;
    TRY_MSG(cfgDriver.getStartupConfigShortnamesOfProcess(pName, startupCfgNames), "ConfigLoader::CreateProcess - Failed to get Process StartupConfigs");

    if (startupCfgNames.empty())
    {
        log::Log(Severity::WARN, "ConfigLoader: No startup config configured for Process '%s', skipping it.", pName.AsStr());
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

    TRY_MSG(ConfigureProcessFCAffiliation(*instance, pConfig), "ConfigLoader::CreateProcess() - ConfigureProcessFCAffiliation() failed");

    if ((pConfig.reportsProcessState == true) && (pConfig.isOneShot == false))
    {
        IConfigLoaderDriver::ShortName arpath;

        TRY_MSG(cfgDriver.getProcessArPath(pName, arpath), "ConfigLoader::CreateProcess() - getProcessArPath failed");

        // improve return value handling.
        static_cast<void>(provider.AppendProcessWithId(arpath.AsStr(), loader.GetAppIDByName(pName.AsStr())));
    }

    return StdReturnType::OK;
}

StdReturnType ConfigLoader::ConfigureProcess(ldr::InstanceIf& instance, ProcessConfig& pConfig)
{
    instance.setCredentials(pConfig.uid, pConfig.gid);

    for (const auto sgid : pConfig.sgids)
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

StdReturnType ConfigLoader::ConfigureProcessStartup(const IConfigLoaderDriver::ShortName& pName)
{
    ldr::InstanceIf* const instance = loader.GetAppInstanceByName(pName.AsStr());

    if (nullptr == instance)
    {
        log::Log(Severity::ERROR, "ConfigureProcessStartup(), no instance found.");
        return StdReturnType::GENERAL_ERROR;
    }

    ldr::Instance* pinstance = static_cast<ldr::Instance*>(instance);
    cfgldr::IConfigLoaderDriver::ShortName noneName;
    // improve return value handling.
    static_cast<void>(noneName.TrySetNonEmptyStr("STARTUP_CONFIGURATION_NONE"));
    // improve return value handling.
    static_cast<void>(pinstance->SetCurrentStartupConfiguration(noneName));

    IConfigLoaderDriver::ShortNames startupCfgNames;
    TRY_MSG(cfgDriver.getStartupConfigShortnamesOfProcess(pName, startupCfgNames), "ConfigLoader::CreateProcess - Failed to get Process StartupConfigs");

    cfgldr::IConfigLoaderDriver::PStartupConfigurations startupConfigurations;

    if (startupCfgNames.empty())
    {
        log::Log(Severity::WARN, "ConfigLoader: No startup config configured for Process '%s', skipping it.", pName.AsStr());
        return StdReturnType::OK;
    }
    // We assume there is only ever a single startup config.
    else if (startupCfgNames.size() > 1U)
    {
        log::Log(Severity::WARN,
                 "ConfigLoader: More than one startup config received. "
                 "Currently only one startup config is supported, taking the first one.");
    }

    for (auto sName : startupCfgNames)
    {
        IConfigLoaderDriver::FGDependencies fgDeps;
        TRY_MSG(cfgDriver.getStartupConfigModeDependencies(pName.AsStr(), sName.AsStr(), fgDeps), "ConfigLoader::ConfigureProcessStartup - Failed to get Process Startup States");

        IConfigLoaderDriver::PStartupConfiguration configuration;
        configuration.configurationName = sName;

        for (auto dep : fgDeps)
        {
            IConfigLoaderDriver::ShortName state = dep.functionGroupState;
            TRY_MSG(configuration.states.try_push_back(state), "ConfigLoader::ConfigureProcessStartup - Failed to append new states in configuration");
        }
        // improve return value handling.
        static_cast<void>(pinstance->AddStartupConfiguration(configuration));
    }

    uint32_t numberOfRestartAttempts = 0;
    StdReturnType status = cfgDriver.getNumberOfRestartAttempts(pName, numberOfRestartAttempts);
    if (status != StdReturnType::OK)
    {
        log::Log(Severity::WARN, "ConfigureProcessStartup() - no number of restart attempts was set, will default to 0");
    }
    pinstance->SetNumberOfRestartAttempts(numberOfRestartAttempts);

    TRY_MSG(ConfigureProcessStartup(*instance, pName, startupCfgNames.front()), "ConfigureProcessStartup() failed");

    for (auto sName : startupCfgNames)
    {
        TRY_MSG(ConfigureProcessStates(*instance, pName, sName), "ConfigureProcessStates(), failed");
    }

    const int32_t registerResult = loader.registerInstance(instance);
    if (registerResult < 0)
    {
        log::Log(Severity::ERROR, "ConfigureProcessStartup(), failed to register instance");
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType ConfigLoader::ConfigureProcessStartup(ldr::InstanceIf& instance, const IConfigLoaderDriver::ShortName& pName, const IConfigLoaderDriver::ShortName& sName)
{
    TRY_MSG(ConfigureProcessTimeouts(instance, pName, sName), "ConfigureProcessTimeouts(), failed");

    TRY_MSG(ConfigureProcessEnvVars(instance, pName, sName), "ConfigureProcessEnvVars(), failed");

    TRY_MSG(ConfigureProcessArguments(instance, pName, sName), "ConfigureProcessArguments(), failed");

    TRY_MSG(ConfigureProcessDependencies(instance, pName, sName), "ConfigureProcessDependencies(), failed");

    TRY_MSG(ConfigureProcessStates(instance, pName, sName), "ConfigureProcessStates(), failed");

    TRY_MSG(ConfigureProcessScheduling(instance, pName, sName), "ConfigureProcessScheduling(), failed");

    TRY_MSG(ConfigureProcessLimits(instance, pName, sName), "ConfigureProcessLimits(), failed");

    TRY_MSG(ConfigureProcessExecutionError(instance, pName, sName), "ConfigureProcessExecutionError(), failed");

    return StdReturnType::OK;
}

StdReturnType ConfigLoader::ConfigureProcessTimeouts(ldr::InstanceIf& instance, const IConfigLoaderDriver::ShortName& pName, const IConfigLoaderDriver::ShortName& sName)
{
    Timeout timeouts;
    TRY_MSG(cfgDriver.getStartupConfigTimeouts(pName, sName, timeouts), "ConfigLoader::ConfigureProcessTimeouts - Failed to get StartupConfig timeouts");

    uint32_t enterTimeout = ldr::DEFAULT_PROCESS_ENTER_TIMEOUT_MS;
    uint32_t exitTimeout = ldr::DEFAULT_PROCESS_EXIT_TIMEOUT_MS;

    if (timeouts.enterTimeoutMs >= 0)
    {
        enterTimeout = static_cast<uint32_t>(timeouts.enterTimeoutMs);
    }
    if (timeouts.exitTimeoutMs >= 0)
    {
        exitTimeout = static_cast<uint32_t>(timeouts.exitTimeoutMs);
    }

    instance.setTimeout(enterTimeout, exitTimeout);

    return StdReturnType::OK;
}

StdReturnType ConfigLoader::ConfigureProcessScheduling(ldr::InstanceIf& instance, const IConfigLoaderDriver::ShortName& pName, const IConfigLoaderDriver::ShortName& sName)
{
    Scheduling scheduling;
    TRY_MSG(cfgDriver.getStartupConfigScheduling(pName, sName, scheduling), "ConfigLoader::ConfigureProcessEnvVars - Failed to get StartupConfig scheduling");

    // We assume that a negative value means "unconfigured".
    // That's why we assert if the posix constants are positive.
    static_assert(SCHED_RR >= 0, "SCHED_RR is negative");
    static_assert(SCHED_OTHER >= 0, "SCHED_OTHER is negative");
    static_assert(SCHED_FIFO >= 0, "SCHED_FIFO is negative");

    // As the input parameter can be separately be configured/unconfigured,
    // we need to read first the default SchedulingParameters and then write
    // only the configured scheduling elements (read-modify-write).
    //
    // WARNING: it is very important that the default SchedulingParameters
    // is already set when this is called!

    // 1. read
    utils::SchedulingParameters sched;
    instance.instattr.get_SchedulingParameters(sched);

    // 2. modify
    Integer policy = sched.Get_SchedulingPolicy(); // PRQA S 3803 # The return value *is* in use
    Integer priority = sched.Get_SchedulingPriority()->sched_priority;
    if (scheduling.isSetPrio)
    {
        priority = scheduling.prio;
    }
    if (scheduling.isSetPolicy)
    {
        policy = scheduling.policy;
    }

    // 3. write
    TRY_MSG(instance.instattr.set_sched(policy, priority), "failed to set scheduling information");

    return StdReturnType::OK;
}

StdReturnType ConfigLoader::ConfigureProcessLimits(ldr::InstanceIf& instance, const IConfigLoaderDriver::ShortName& pName, const IConfigLoaderDriver::ShortName& sName)
{
    IConfigLoaderDriver::Limits limits;
    TRY_MSG(cfgDriver.getStartupConfigLimits(pName, sName, limits), "ConfigLoader::ConfigureProcessLimits - Failed to get StartupConfig process limits");

    if (limits.heap >= 0)
    {
        utils::ProcessLimit pLimit(utils::ProcessLimit::LimitType::HEAP, static_cast<utils::ProcessLimit::LimitValue>(limits.heap));
        TRY_MSG(instance.SetProcessLimit(pLimit), "ConfigLoader::ConfigureProcessLimits - Failed to set process limit HEAP");
    }

    if (limits.memory >= 0)
    {
        utils::ProcessLimit pLimit(utils::ProcessLimit::LimitType::ADDRESSSPACE, static_cast<utils::ProcessLimit::LimitValue>(limits.memory));
        TRY_MSG(instance.SetProcessLimit(pLimit), "ConfigLoader::ConfigureProcessLimits - Failed to set process limit ADDRESSSPACE");
    }

    if (limits.stack >= 0)
    {
        utils::ProcessLimit pLimit(utils::ProcessLimit::LimitType::STACK, static_cast<utils::ProcessLimit::LimitValue>(limits.stack));
        TRY_MSG(instance.SetProcessLimit(pLimit), "ConfigLoader::ConfigureProcessLimits - Failed to set process limit STACK");
    }

    if (limits.cpu >= 0) // SWS_EM_02103
    {
        utils::ProcessLimit pLimit(utils::ProcessLimit::LimitType::CPU, static_cast<utils::ProcessLimit::LimitValue>(limits.cpu));
        TRY_MSG(instance.SetProcessLimit(pLimit), "ConfigLoader::ConfigureProcessLimits - Failed to set process limit CPU");
    }

    return StdReturnType::OK;
}

StdReturnType ConfigLoader::ConfigureProcessEnvVars(ldr::InstanceIf& instance, const IConfigLoaderDriver::ShortName& pName, const IConfigLoaderDriver::ShortName& sName)
{
    IConfigLoaderDriver::EnvVars envVars;
    TRY_MSG(cfgDriver.getStartupConfigEnvVars(pName.AsStr(), sName.AsStr(), envVars), "ConfigLoader::ConfigureProcessEnvVars - Failed to get StartupConfig EnvVars");

    for (auto& envVar : envVars)
    {
        const int32_t addEnvResult = instance.envars.add_env(envVar.AsStr());
        if (addEnvResult < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
    }

    return StdReturnType::OK;
}

StdReturnType ConfigLoader::ConfigureProcessArguments(ldr::InstanceIf& instance, const IConfigLoaderDriver::ShortName& pName, const IConfigLoaderDriver::ShortName& sName)
{
    IConfigLoaderDriver::Options opts;
    TRY_MSG(cfgDriver.getStartupConfigOptions(pName.AsStr(), sName.AsStr(), opts), "ConfigLoader::ConfigureProcessArguments - Failed to get StartupConfig Options");
    for (auto& opt : opts)
    {
        const int32_t addArgResult = instance.arguments.add_arg(opt.AsStr());
        if (addArgResult < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
    }

    return StdReturnType::OK;
}

StdReturnType ConfigLoader::ConfigureProcessDependencies(ldr::InstanceIf& instance, const IConfigLoaderDriver::ShortName& pName, const IConfigLoaderDriver::ShortName& sName)
{
    IConfigLoaderDriver::Dependencies deps;
    TRY_MSG(cfgDriver.getStartupConfigExecutionDependencies(pName.AsStr(), sName.AsStr(), deps), "ConfigLoader::ConfigureProcessDependencies - Failed to get Process Dependencies");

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

StdReturnType ConfigLoader::IsStateNameInConfigurationFuncGroup(IConfigLoaderDriver::ShortName& funcGroupStateName, IConfigLoaderDriver::ShortName& funcGroup, bool* found)
{
    *found = false;

    IConfigLoaderDriver::ShortNames funcGroupStateShortNames;
    TRY_MSG(cfgDriver.getModeDeclarationsOfModeGroup(funcGroup, funcGroupStateShortNames), "ConfigLoader::IsStateNameInFuncGroups - Failed getting FunctionGroupState names");

    for (auto name : funcGroupStateShortNames)
    {
        // log::Log(Severity::WARN, "Comparing %s vs %s", fgName.AsStr(), fgStateName.AsStr());
        if (name.Eq(funcGroupStateName))
        {
            *found = true;
            break;
        }
    }
    return StdReturnType::OK;
}

StdReturnType ConfigLoader::RemoveSurplusStates()
{
    FuncGroupId fgGroupStorageIds[utils::MAX_FUNC_GROUP];
    uint32_t fgGroupStorageIdsSize;

    TRY_MSG(loader.GetListOfFuncGroupIds(fgGroupStorageIds, &fgGroupStorageIdsSize, utils::MAX_FUNC_GROUP), "RemoveSurplusStates - Cannot get list of funcgroup ids");
    for (uint32_t i = 0; i < fgGroupStorageIdsSize; ++i)
    {
        FuncGroupId fgId = fgGroupStorageIds[i];

        fga::FuncGroupName fgName;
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

        TRY_MSG(loader.GetListOfFuncGroupStateIds(fgId, fgGroupStateStorageIds, &fgGroupStateStorageIdsSize, utils::MAX_FUNC_GROUP_STATE_PER_FG), "RemoveSurplusStates - Could not get list of states");

        for (uint32_t ii = 0; ii < fgGroupStateStorageIdsSize; ++ii)
        {
            FuncGroupStateId fgStateId = fgGroupStateStorageIds[ii];
            // skip off state
            if (fgStateId == FuncGroupStateId::OFF)
            {
                continue;
            }

            fga::FuncGroupStateName fgStateName;
            TRY_MSG(loader.GetFuncGroupState(fgId, fgStateId, fgStateName), "RemoveSurplusStates - Cannot get function group state name");

            bool found = false;
            // improve return value handling.
            static_cast<void>(IsStateNameInConfigurationFuncGroup(fgStateName, fgName, &found));
            if (!found)
            {
                log::Log(Severity::WARN, "State %s::%s must be removed, since its no longer in the configuration file.", fgName.AsStr(), fgStateName.AsStr());
                TRY_MSG(loader.UnlinkApplicationsFromState(fgId, fgStateId), "RemoveSurplusStates - Could not unlink applications from state");
                TRY_MSG(loader.FuncGroupState_Remove(fgStateName.AsStr(), fgId), "Cannot remove state.");
            }
        }
    }

    return StdReturnType::OK;
}

StdReturnType ConfigLoader::ConfigureProcessStates(ldr::InstanceIf& instance, const IConfigLoaderDriver::ShortName& pName, const IConfigLoaderDriver::ShortName& sName)
{
    IConfigLoaderDriver::FGDependencies fgDeps;
    TRY_MSG(cfgDriver.getStartupConfigModeDependencies(pName.AsStr(), sName.AsStr(), fgDeps), "ConfigLoader::ConfigureProcessStates - Failed to get Process Startup States");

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

StdReturnType ConfigLoader::ConfigureProcessExecutionError(ldr::InstanceIf& instance, const IConfigLoaderDriver::ShortName& pName, const IConfigLoaderDriver::ShortName& sName)
{
    uint32_t executionError;
    TRY_MSG(cfgDriver.getStartupConfigExecutionError(pName, sName, executionError), "ConfigLoader::ConfigureProcessExecutionError - Failed to get StartupConfig timeouts");

    if (executionError >= 1)
    {
        TRY_MSG(instance.SetProcessExecutionError(executionError), "ConfigLoader::ConfigureProcessExecutionError- Failed to set ProcessExecutionError");
    }
    return StdReturnType::OK;
}

} // namespace cfgldr
} // namespace exm
