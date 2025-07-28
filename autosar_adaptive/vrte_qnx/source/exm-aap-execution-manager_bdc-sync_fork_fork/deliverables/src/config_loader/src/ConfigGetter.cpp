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

/// @file      ConfigGetter.cpp
/// @brief     Definition of ConfigGetter
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Avnish Kasbi

#include "cfgldr/ConfigGetter.hpp"
#include "utils/MutexGuard.hpp"
#include "utils/ApplicationInfo.hpp"
#include "log/ILog.hpp"

namespace exm
{
namespace cfgldr
{

ConfigGetter::ConfigGetter(cfgldr::IConfigLoaderDriver& cfgDrv)
        : IConfigGetter(), m_cfgDriver(cfgDrv), m_configMutex(utils::Mutex::MutexVariant::RECURSIVE_LOCK)
{
}

ConfigGetter::~ConfigGetter() = default;

StdReturnType ConfigGetter::GetAppDependencies(
        const IConfigLoaderDriver::ShortName& process_name,
        cfgldr::DependenciesWithShortName& dependencies,
        const IConfigLoaderDriver::ShortName& startupConfigName)
{
    // coverity[STACK_USE] I have  confirmed that the stack size does not exceed 256 KB, so there's no problem.
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
    // coverity[autosar_cpp14_m3_4_1_violation] Cannot reduce scope because it is used in TRY macro
    IConfigLoaderDriver::ShortNames startupConfigShortnames;
    IConfigLoaderDriver::Dependencies deps;
    IConfigLoaderDriver::ShortName pName;

    LOCK(m_configMutex, "ConfigGetter::GetAppDependencies - m_configMutex acquisition failed.", StdReturnType::FATAL_ERROR);

    TRY(m_cfgDriver.getStartupConfigShortnamesOfProcess(process_name, startupConfigShortnames));

    TRY_MSG(m_cfgDriver.getStartupConfigExecutionDependencies(process_name.AsStr(), startupConfigName.AsStr(), deps),
            "GetAppDependencies:Failed to get Execution Dependency");

    exm::utils::Dependency<IConfigLoaderDriver::ShortName> deps_internal(pName, utils::DependencyType::RUNNING);

    for (auto dep : deps)
    {
        deps_internal.app = dep.Process;
        deps_internal.type = static_cast<utils::DependencyType>(dep.type);
        TRY_MSG(dependencies.try_push_back(deps_internal), "GetAppDependencies: Error while pushing dependency");
    }

    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
            "ConfigGetter::GetAppDependencies successfully retrieved app dependencies for %s ", process_name.AsStr()));
    log::Log(Severity::CT_DEBUG, log_message.AsStr());
    return StdReturnType::OK;
}

/* RULECHECKER_comment(5, 1, check_max_cyclomatic_complexity, "Not so difficult to read the codes now. We will reduce cyclomatic complexity
 * after refactoring.", true) */
/* RULECHECKER_comment(3, 1, check_max_control_nesting_depth, "Not so difficult to read the codes now. We will reduce nesting depth after
 * refactoring.", true) */
/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StdReturnType ConfigGetter::GetAppResolvers(
        const cfgldr::IConfigLoaderDriver::ShortName& process_name,
        cfgldr::ResolversWithShortName& resolvers,
        const cfgldr::IConfigLoaderDriver::AutosarArPath& fggroup,
        const cfgldr::IConfigLoaderDriver::AutosarArPath& fgstate)
{
    // coverity[STACK_USE] I have  confirmed that the stack size does not exceed 256 KB, so there's no problem.
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
    IConfigLoaderDriver::ShortNames processShortnames;
    cfgldr::DependenciesWithShortName deps;
    IConfigLoaderDriver::ShortName pName;

    exm::utils::Dependency<IConfigLoaderDriver::ShortName> deps_internal(pName, utils::DependencyType::RUNNING);

    LOCK(m_configMutex, "ConfigGetter::GetAppResolvers - m_configMutex acquisition failed.", StdReturnType::FATAL_ERROR);

    TRY(m_cfgDriver.getProcessShortnames(processShortnames));

    for (auto process : processShortnames)
    {
        // coverity[STACK_USE] I have  confirmed that the stack size does not exceed 256 KB, so there's no problem.
        // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
        IConfigLoaderDriver::ShortNames startupConfigShortnames;
        TRY(m_cfgDriver.getStartupConfigShortnamesOfProcess(process, startupConfigShortnames));
        // find the configuration name for this process for this state
        IConfigLoaderDriver::ShortName configurationNameForState;
        for (auto sName : startupConfigShortnames)
        {
            bool done = false;
            // coverity[STACK_USE] I have  confirmed that the stack size does not exceed 256 KB, so there's no problem.
            // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
            IConfigLoaderDriver::FGDependencies fgDeps;
            TRY_MSG(m_cfgDriver.getStartupConfigModeDependencies(process.AsStr(), sName.AsStr(), fgDeps),
                    "ConfigLoader::ConfigureProcessStartup - Failed to get Process Startup States");

            // there are no dependencies
            // from this config
            if (fgDeps.size() == 0U)
            {
                continue;
            }
            // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
            for (auto dep : fgDeps)
            {
                if (fggroup.Eq(dep.functionGroup) && fgstate.Eq(dep.functionGroupState))
                {
                    configurationNameForState = sName;
                    done = true;
                    break;
                }
            }
            if (done)
            {
                break;
            }
        }

        // there is no configuration for this state so
        // no dependencies to be taken into consideration
        // by this process
        if (configurationNameForState.IsEmpty())
        {
            continue;
        }

        TRY(GetAppDependencies(process, deps, configurationNameForState));
        for (auto dep : deps)
        {
            if (dep.app.Eq(process_name))
            {
                deps_internal.app = process;
                deps_internal.type = dep.type;
                TRY_MSG(resolvers.try_push_back(deps_internal), "GetAppResolvers: Failed while updating resolvers");
            }
        }
        // clear the deps for next iteration
        deps.clear();
    }

    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
            "ConfigGetter::GetAppResolvers successfully retrieved app resolvers for %s ", process_name.AsStr()));
    log::Log(Severity::CT_DEBUG, log_message.AsStr());
    return StdReturnType::OK;
}

/* RULECHECKER_comment(2, 1, check_max_cyclomatic_complexity, "Not so difficult to read the codes now. We will reduce cyclomatic complexity
 * after refactoring.", true) */
StdReturnType ConfigGetter::GetAppInfo(
        const cfgldr::IConfigLoaderDriver::ShortName& process_name,
        utils::ApplicationInfo& appInfo,
        const cfgldr::IConfigLoaderDriver::ShortName& startupConfigName)
{
    (void)startupConfigName;
    cfgldr::ProcessConfig processConfig;
    Timeout timeouts;

    LOCK(m_configMutex, "ConfigGetter::GetAppInfo - m_configMutex acquisition failed.", StdReturnType::FATAL_ERROR);

    TRY_MSG(m_cfgDriver.getStartupConfigTimeouts(process_name, startupConfigName, timeouts), "GetAppInfo: Failed to get Timeouts");

    TRY_MSG(m_cfgDriver.getProcessConfig(process_name, processConfig), "GetAppInfo: Failed to get ProcessConfig");

    TRY_MSG(m_cfgDriver.getStartupConfigTerminationBehavior(process_name, startupConfigName, processConfig),
            "GetAppInfo: Failed to get termination behavior");

    if (m_cfgDriver.getNumberOfRestartAttempts(process_name, appInfo.numberOfRestartAttempts) != StdReturnType::OK)
    {
        log::Log(Severity::WARN, "GetAppInfo: Number of restart attempts couldn't be gathered, it will be defaulted to 0");
    }

    appInfo.isOneShot = processConfig.isOneShot;
    appInfo.isReporting = processConfig.reportsProcessState;
    appInfo.start_timeout = timeouts.enterTimeoutMs;
    appInfo.stop_timeout = timeouts.exitTimeoutMs;

    uint32_t exeError;
    TRY_MSG(m_cfgDriver.getStartupConfigExecutionError(process_name, startupConfigName, exeError),
            "GetAppInfo: Failed to get processExecutionError");

    appInfo.executionError = exeError;
    if (processConfig.processFCAffiliation.Eq("PLATFORM_HEALTH_MANAGEMENT"))
    {
        appInfo.role = utils::ApplicationInfo::Role::PHM;
    }
    else if (processConfig.processFCAffiliation.Eq("STATE_MANAGEMENT"))
    {
        appInfo.role = utils::ApplicationInfo::Role::SM;
    }
    else
    {
        appInfo.role = utils::ApplicationInfo::Role::NoRole;
    }

    if (processConfig.processFCAffiliation.Eq("PLATFORM_HEALTH_MANAGEMENT"))
    {
        appInfo.role = utils::ApplicationInfo::Role::PHM;
    }
    else if (processConfig.processFCAffiliation.Eq("STATE_MANAGEMENT"))
    {
        appInfo.role = utils::ApplicationInfo::Role::SM;
    }
    else
    {
        appInfo.role = utils::ApplicationInfo::Role::NoRole;
    }

    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
            "ConfigGetter::GetAppInfo successfully retrieved app info for %s ", process_name.AsStr()));
    log::Log(Severity::CT_DEBUG, log_message.AsStr());

    return StdReturnType::OK;
}
/* RULECHECKER_comment(5, 1, check_max_instructions, "Not so difficult to read the codes now. We will reduce number of instructions
 * after refactoring.", true) */
/* RULECHECKER_comment(3, 1, check_max_cyclomatic_complexity, "Not so difficult to read the codes now. We will reduce cyclomatic complexity
 * after refactoring.", true) */
/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StdReturnType ConfigGetter::GetStaticAttr(
        const cfgldr::IConfigLoaderDriver::ShortName& process_name,
        utils::ProcessStaticAttributes& attributes,
        const cfgldr::IConfigLoaderDriver::ShortName& startupConfigName,
        prd::ListEnvVariablesAndArguments& listEnvAndArg)
{
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
    cfgldr::ProcessConfig processConfig;
    // coverity[STACK_USE] I have  confirmed that the stack size does not exceed 256 KB, so there's no problem.
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
    IConfigLoaderDriver::ShortNames startupConfigShortnames;

    LOCK(m_configMutex, "ConfigGetter::GetStaticAttr - m_configMutex acquisition failed.", StdReturnType::FATAL_ERROR);

    TRY_MSG(m_cfgDriver.getProcessConfig(process_name, processConfig), "GetStaticAttr:Failed to get ProcessConfig");
    TRY_MSG(m_cfgDriver.getStartupConfigEnvVars(process_name.AsStr(), startupConfigName.AsStr(), listEnvAndArg.envVars),
            "GetStaticAttr: Failed to get Env var");
    TRY_MSG(m_cfgDriver.getStartupConfigOptions(process_name.AsStr(), startupConfigName.AsStr(), listEnvAndArg.options),
            "GetStaticAttr: Failed to get Options");

    bool hasProcessIdentifierAlready = false;
    uint32_t pidentifierLength = static_cast<uint32_t>(strlen(utils::PROCESS_IDENTIFIER_ENV_VAR));

    for (auto env : listEnvAndArg.envVars)
    {
        if (env.Len() >= pidentifierLength)
        {
            IConfigLoaderDriver::EnvVar tmp;
            TRY_MSG(tmp.TrySetNonEmptyStr(env), "GetStaticAttr: Failed to set string");

            TRY_MSG(tmp.TryTruncate(pidentifierLength), "GetStaticAttr: Failed to truncate string");
            if (tmp.Eq(utils::PROCESS_IDENTIFIER_ENV_VAR))
            {
                hasProcessIdentifierAlready = true;
                break;
            }
        }
    }

// update execName, execPath, envVars,envCount, execArgv ,argvCount
// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT cannot cover true state as utils::String::TrySetStr is an external functionality and cannot be forced to fail. Uncovered route is reviewed to match the method design.>
    #    pragma CTC SKIP
    #endif

    TRY_MSG(attributes.execName.TrySetStr(processConfig.exeName), "GetStaticAttr: Failed to set exeName");

    TRY_MSG(attributes.execPath.TrySetStr(processConfig.exeArPath), "GetStaticAttr: Failed to set exeArPath");

    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on

    // Add environment variables (PROCESS_IDENTIFIER and EXECUTABLE_VERSION) for ExecutionClientExt.
    // to be pushed to the env var vector, env vars like logtrace parameters and exeversion need to bw in key=value format
    const char* const formatStr = "%s=%s";

    utils::String<ldr::ARG_ENV_SIZE> processIdentifierString;

// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT cannot cover true state as utils::String::TryPrintInto is an external functionality and cannot be forced to fail. Uncovered route is reviewed to match the method design.>
    #    pragma CTC SKIP
    #endif

    TRY(processIdentifierString.TryPrintInto(formatStr, utils::PROCESS_IDENTIFIER_ENV_VAR, process_name.AsStr()));

    utils::String<ldr::ARG_ENV_SIZE> exeVersionString;

    TRY(exeVersionString.TryPrintInto(formatStr, utils::EXECUTABLE_VERSION_ENV_VAR, processConfig.exeVersion.AsStr()));

    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on

    // envVar first entry is the exename
    if (!hasProcessIdentifierAlready)
    {
// clang-format off
        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ANNOTATION <UT cannot cover true state as utils::vector::try_push_back is an external functionality and cannot be forced to fail. Uncovered route is reviewed to match the method design.>
        #    pragma CTC SKIP
        #endif
        TRY_MSG(listEnvAndArg.envVars.try_push_back(processIdentifierString), "GetStaticAttr: failed to add exename to envvar");
        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ENDSKIP
        #endif
        // clang-format on
    }

    TRY_MSG(listEnvAndArg.envVars.try_push_back(exeVersionString), "GetStaticAttr: failed to push exeversion");

    for (uint32_t env = 0U; env < listEnvAndArg.envVars.size(); env++)
    {
// clang-format off
        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ANNOTATION <UT cannot cover true state as utils::vector::try_push_back is an external functionality and cannot be forced to fail. Uncovered route is reviewed to match the method design.>
        #    pragma CTC SKIP
        #endif
        TRY_MSG(listEnvAndArg.pEnvVars.try_push_back(listEnvAndArg.envVars[env].AsStr()), "GetStaticAttr: Failed to push envVar");
        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ENDSKIP
        #endif
        //clang-format on
    }

    attributes.execEnvVars = listEnvAndArg.pEnvVars.data();
    attributes.envCount = listEnvAndArg.pEnvVars.size();

    // First arg should be executable path
    if (attributes.execPath.IsEmpty())
    {
        log::Log(Severity::ERROR, "GetStaticAttr : execpath is empty");
        return StdReturnType::GENERAL_ERROR;
    }

    // improve return value handling.
    static_cast<void>(listEnvAndArg.pOptions.try_push_back(attributes.execPath.AsStr()));

    for (uint32_t opt = 0U; opt < listEnvAndArg.options.size(); opt++)
    {
        TRY_MSG(listEnvAndArg.pOptions.try_push_back(listEnvAndArg.options[opt].AsStr()), "GetStaticAttr:Failed to push Args");
    }

    // The upper limit for Arguments is utils::MAX_ARGUMENTS
    if (listEnvAndArg.pOptions.size() > utils::MAX_ARGUMENTS)
    {
        log::Log(Severity::ERROR, "GetStaticAttr : Arguments exceeds the limit");
        return StdReturnType::GENERAL_ERROR;
    }

    attributes.execArgv = listEnvAndArg.pOptions.data();
    attributes.argvCount = listEnvAndArg.options.size() + 1U;

    // ExecInstanceAttr
    // cpumask and qnx_secpol_type
    if (0U != processConfig.coreMask)
    {
        TRY(attributes.execInstAttrinfo.set_cpumask(processConfig.coreMask));
    }

    if (!processConfig.secPolTypeName.IsEmpty())
    {
        TRY(attributes.execInstAttrinfo.set_qnx_secpol_type(processConfig.secPolTypeName.AsStr()));
    }
    // execCwd
    char buf[utils::MAX_LENGTH_OF_PATH];

    const char* lastSlash = strrchr(attributes.execPath.AsStr(), static_cast<int>('/'));

    // Find the last slash in the path of the application instance
    if (nullptr == lastSlash)
    {
        log::Log(Severity::ERROR, "GetStaticAttr : Error while getting last slash");
        return StdReturnType::GENERAL_ERROR;
    }

    // Get the size of the path without the executable
    size_t const pathLengthNoExec = utils::GetPtrDiffUnsigned(lastSlash, attributes.execPath.AsStr()) + 1U;

    // Copy path without executable into out parameter for working directory
    // clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT cannot cover true state as snprintf is an external functionality and cannot be forced to fail. Uncovered route is reviewed to match the method design.>
    #    pragma CTC SKIP
    #endif

    if (snprintf(buf, pathLengthNoExec, "%s", attributes.execPath.AsStr()) < 0)
    {
        log::Log(Severity::ERROR, "GetStaticAttr : Error while copying path");
        return StdReturnType::GENERAL_ERROR;
    }
    
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on

    TRY_MSG(attributes.execCwd.TrySetNonEmptyStr(buf), "GetStaticAttr: Failed to push cwd");

    // credentials
    if (processConfig.isSetUid && processConfig.isSetGid)
    {
        attributes.execInstAttrinfo.set_credentials(processConfig.uid, processConfig.gid);
    }
    for (gid_t sgroup : processConfig.sgids)
    {
        TRY_MSG(attributes.execInstAttrinfo.push_supplementary_group(sgroup), "GetStaticAttr: Failed to push Supplementary group");
    }

    // sched_param
    cfgldr::Scheduling scheduling;
    TRY_MSG(m_cfgDriver.getStartupConfigScheduling(process_name, startupConfigName, scheduling), "GetStaticAttr: Failed to get scheduling");

    if ((scheduling.isSetPolicy) && (scheduling.isSetPrio))
    {
        static_cast<void>(attributes.execInstAttrinfo.set_sched(scheduling.policy, scheduling.prio));
    }

    // limits
    IConfigLoaderDriver::Limits limits;
    TRY_MSG(m_cfgDriver.getStartupConfigLimits(process_name, startupConfigName, limits), "GetStaticAttr: Failed to get limits");

    if (limits.heap >= 0)
    {
        utils::ProcessLimit plimit_heap(utils::ProcessLimit::LimitType::HEAP, limits.heap);
        TRY_MSG(attributes.execInstAttrinfo.SetProcessLimit(plimit_heap), "GetStaticAttr: Failed to set heap limit");
    }
    if (limits.memory >= 0)
    {
        utils::ProcessLimit plimit_mem(utils::ProcessLimit::LimitType::ADDRESSSPACE, limits.memory);
        TRY_MSG(attributes.execInstAttrinfo.SetProcessLimit(plimit_mem), "GetStaticAttr: Failed to set memory limit");
    }
    if (limits.stack >= 0)
    {
        utils::ProcessLimit plimit_ram(utils::ProcessLimit::LimitType::STACK, limits.stack);
        TRY_MSG(attributes.execInstAttrinfo.SetProcessLimit(plimit_ram), "GetStaticAttr: Failed to set stack limit");
    }
    if (limits.cpu >= 0) // SWS_EM_02103
    {
        utils::ProcessLimit plimit_cpu(utils::ProcessLimit::LimitType::CPU, limits.cpu);
        TRY_MSG(attributes.execInstAttrinfo.SetProcessLimit(plimit_cpu), "GetStaticAttr: Failed to set cpu limit");
    }

    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
            "ConfigGetter::GetStaticAttr successfully retrieved attributes for %s ", process_name.AsStr()));
    log::Log(Severity::CT_DEBUG, log_message.AsStr());
    return StdReturnType::OK;
}

StdReturnType ConfigGetter::GetEmProcessConfig(cfgldr::EmProcessConfig& emProcessConfig)
{
    TRY_MSG(m_cfgDriver.getEmProcessConfig(emProcessConfig), "GetEmProcessConfig:Failed to get Execution Management process config");
    log::Log(Severity::CT_DEBUG, "ConfigGetter::GetEmProcessConfig successfully retrieved EM process config");
    return StdReturnType::OK;
}

} // namespace cfgldr
} // namespace exm
