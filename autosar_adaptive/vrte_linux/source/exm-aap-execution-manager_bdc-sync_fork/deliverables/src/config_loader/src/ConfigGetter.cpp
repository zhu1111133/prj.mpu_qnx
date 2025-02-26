//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      ConfigGetter.cpp
/// @brief     Definition of ConfigGetter
/// @copyright Robert Bosch GmbH  2018
/// @author    Avnish Kasbi




// --------------------------------------------- EXPERIMENT!!! ---------------------------------------------

#include "utils/IMutex.hpp"
#include <pthread.h>
#include <stdint.h>
#include "utils/c/errno.hpp" //wrapper to prevent direct inclusion of libc headers
#include "utils/Types.hpp"

namespace exm
{
namespace utils
{

class MutexRecursive : public IMutex
{
public:
    /// Default Constructor initializes mutex to PTHREAD_MUTEX_NORMAL type.
    MutexRecursive();

    /// Destructor destroys mutex.
    ~MutexRecursive() override;

    /// @brief copy constructor not needed
    MutexRecursive(const MutexRecursive&) = delete;

    /// @brief copy assignment operator not needed
    MutexRecursive& operator=(const MutexRecursive&) = delete;

    /// Lock the Mutex
    ///
    /// @return StdReturnType
    /// @retval  OK = success
    /// @retval  GENERAL_ERROR = failed
    virtual StdReturnType Lock() override;

    /// Try to lock the Mutex
    /// Returns an error if mutex is already locked.
    ///
    /// @return StdReturnType
    /// @retval  OK = success
    /// @retval  GENERAL_ERROR = failed
    /// @retval  INVALID_STATE = mutex is already locked
    virtual StdReturnType TryLock() override;

    /// Unlock the Mutex
    ///
    /// @return StdReturnType
    /// @retval  OK = success
    /// @retval  GENERAL_ERROR = failed
    virtual StdReturnType Unlock() override;

protected:
    /// @brief   Pthread mutex
    pthread_mutex_t pmutex;

private:
    /// flag that marks if mutex is operational
    bool working_object;
};

MutexRecursive::MutexRecursive()
    : IMutex()
    , pmutex()
    , working_object(false) // lets be pessimistic by default...
{
    pthread_mutexattr_t mutex_attribute;

    if (0 == pthread_mutexattr_init(&mutex_attribute))
    { // PRQA S 4127 # This is how you check for
        // an error with pthreads.
        if (0 == pthread_mutexattr_settype(&mutex_attribute, PTHREAD_MUTEX_RECURSIVE))
        { // PRQA S 4127
            // # This is
            // how you
            // check for
            // an error
            // with
            // pthreads.
            if (0 == pthread_mutex_init(&pmutex, &mutex_attribute))
            { // PRQA S 4127 # This is how
                // you check for an error with
                // pthreads.
                // now we have working object
                working_object = true;
            } // else --> working_object is already false
        }     // else --> working_object is already false

        // according to POSIX it's safe to destroy attributes object once we used it
        // http://pubs.opengroup.org/onlinepubs/9699919799/functions/pthread_mutexattr_destroy.html
        // After a mutex attributes object has been used to initialize one or more mutexes,
        // any function affecting the attributes object (including destruction)
        // shall not affect any previously initialized mutexes.

        // error checking not performed here as error doesn't affect functionality of the class
        // why shall we invalidate a potentially working mutex?
        if (0 != pthread_mutexattr_destroy(&mutex_attribute)) // PRQA S 4127 # This is how you check
        {                                                     // for an error with pthreads.
            // error
            // do nothing
        }
    } // else --> working_object is already false
    static_cast<void>(pmutex);
}

MutexRecursive::~MutexRecursive()
{
    if (working_object)
    {
        // error checking not performed
        // even if you get an error, then what you can do???
        if (0 != pthread_mutex_destroy(&pmutex)) // PRQA S 4127 # This is how you check for an error
        {                                        // with pthreads.
            // error
            // do nothing
        }
    }
} // Not covered: Only the deleting destructor is not covered. We don't use the heap.

StdReturnType MutexRecursive::Lock()
{
    if (working_object)
    {
        if (0 == pthread_mutex_lock(&pmutex)) // PRQA S 4127 # This is how you check for an error
        {                                     // with pthreads.
            return StdReturnType::OK;
        }
        else
        {
            // Locking failed, so set mutex to non-operational
            working_object = false;
        }
    }

    return StdReturnType::GENERAL_ERROR;
}

StdReturnType MutexRecursive::TryLock()
{
    if (working_object)
    {

        const int32_t result = pthread_mutex_trylock(&pmutex);
        (void)pmutex; // Unused output parameter

        if (0 == result) // PRQA S 4127 # This is how you check for an error
        {                // with pthreads.
            return StdReturnType::OK;
        }
        else
        {
            if (EBUSY == result)
            {
                //Locking failed, but due to mutex being already taken.
                return StdReturnType::INVALID_STATE;
            }
            else
            {
                // Locking failed, so set mutex to non-operational
                working_object = false;
                return StdReturnType::GENERAL_ERROR;
            }
        }
    }
    (void)pmutex;
    return StdReturnType::GENERAL_ERROR;
}

StdReturnType MutexRecursive::Unlock()
{
    if (working_object)
    {
        if (0 == pthread_mutex_unlock(&pmutex)) // PRQA S 4127 # This is how you check for an error
        {                                       // with pthreads.
            return StdReturnType::OK;
        }
        else
        {
            // Unlocking failed, so set mutex to non-operational
            working_object = false;
        }
    }

    return StdReturnType::GENERAL_ERROR;
}

} /* namespace fgm */
} /* namespace exm */

// Working on the assumption that there is only 1 ConfigGetter in the system, instead of putting the MutexRecursive
// in the class declaration properly, just have a static instance here for this one file for now...
static exm::utils::MutexRecursive s_configMutex;

// --------------------------------------------- END OF EXPERIMENT! ---------------------------------------------

#include "utils/MutexGuard.hpp"

#include "cfgldr/ConfigGetter.hpp"

namespace exm
{
namespace cfgldr
{

ConfigGetter::ConfigGetter(cfgldr::IConfigLoaderDriver& cfgDrv)
    : IConfigGetter(), m_cfgDriver(cfgDrv) { }

ConfigGetter::~ConfigGetter(){}

StdReturnType ConfigGetter::GetAppDependencies(const IConfigLoaderDriver::ShortName& process_name, cfgldr::DependenciesWithShortName& dependencies, const IConfigLoaderDriver::ShortName& startupConfigName)
{

    IConfigLoaderDriver::ShortNames startupConfigShortnames;
    IConfigLoaderDriver::Dependencies deps;
    IConfigLoaderDriver::ShortName pName;
    LOCK(s_configMutex, "ConfigGetter::GetAppDependencies - s_configMutex acquisition failed.", StdReturnType::FATAL_ERROR);

    TRY(m_cfgDriver.getStartupConfigShortnamesOfProcess(process_name, startupConfigShortnames));

    TRY_MSG(m_cfgDriver.getStartupConfigExecutionDependencies(process_name.AsStr(), startupConfigName.AsStr(), deps),
                         "GetAppDependencies:Failed to get Execution Dependency");

    exm::utils::Dependency<IConfigLoaderDriver::ShortName> deps_internal(pName, utils::DependencyType::RUNNING);

    for(auto dep : deps)
    {
        deps_internal.app = dep.Process;
        deps_internal.type = static_cast<utils::DependencyType>(dep.type);
        TRY_MSG(dependencies.try_push_back(deps_internal), "GetAppDependencies: Error while pushing dependency");
    }

    return StdReturnType::OK;
}

StdReturnType ConfigGetter::GetAppResolvers(const cfgldr::IConfigLoaderDriver::ShortName& process_name, cfgldr::ResolversWithShortName& resolvers, const cfgldr::IConfigLoaderDriver::ShortName& fggroup, const cfgldr::IConfigLoaderDriver::ShortName& fgstate)
{

    IConfigLoaderDriver::ShortNames processShortnames;
    cfgldr::DependenciesWithShortName deps;
    IConfigLoaderDriver::ShortName pName;
    LOCK(s_configMutex, "ConfigGetter::GetAppResolvers - s_configMutex acquisition failed.", StdReturnType::FATAL_ERROR);

    exm::utils::Dependency<IConfigLoaderDriver::ShortName> deps_internal(pName, utils::DependencyType::RUNNING);

    TRY(m_cfgDriver.getProcessShortnames(processShortnames));

    for(auto process : processShortnames)
    {
        IConfigLoaderDriver::ShortNames startupConfigShortnames;
        TRY(m_cfgDriver.getStartupConfigShortnamesOfProcess(process, startupConfigShortnames));
        // find the configuration name for this process for this state
        IConfigLoaderDriver::ShortName configurationNameForState;
        for(auto sName : startupConfigShortnames){
            bool done = false;
            IConfigLoaderDriver::FGDependencies fgDeps;
            TRY_MSG(m_cfgDriver.getStartupConfigModeDependencies(process.AsStr(), sName.AsStr(), fgDeps), "ConfigLoader::ConfigureProcessStartup - Failed to get Process Startup States");

            // there are no dependencies
            // from this config
            if(fgDeps.size() == 0){
                continue;
            }
            for(auto dep : fgDeps){
                if(fggroup.Eq(dep.functionGroup) && fgstate.Eq(dep.functionGroupState)){
                    configurationNameForState = sName;
                    done = true;
                    break;
                }
            }
            if(done){
                break;
            }
        }

        // there is no configuration for this state so
        // no dependencies to be taken into consideration
        // by this process
        if(configurationNameForState.IsEmpty()){
            continue;
        }

        TRY(GetAppDependencies(process, deps, configurationNameForState));
        for(auto dep: deps)
        {
            if(dep.app.Eq(process_name))
            {
                deps_internal.app = process;
                deps_internal.type = dep.type;
                TRY_MSG(resolvers.try_push_back(deps_internal),"GetAppResolvers: Failed while updating resolvers");
            }
        }
        //clear the deps for next iteration
        deps.clear();
    }
    return StdReturnType::OK;
}

StdReturnType ConfigGetter::GetAppInfo(const cfgldr::IConfigLoaderDriver::ShortName& process_name, utils::ApplicationInfo& appInfo, const cfgldr::IConfigLoaderDriver::ShortName& startupConfigName)
{

    (void)startupConfigName;
    cfgldr::ProcessConfig processConfig;
    Timeout timeouts;
    LOCK(s_configMutex, "ConfigGetter::GetAppInfo - s_configMutex acquisition failed.", StdReturnType::FATAL_ERROR);

    TRY_MSG(m_cfgDriver.getStartupConfigTimeouts(process_name, startupConfigName, timeouts), "GetAppInfo: Failed to get Timeouts");

    TRY_MSG(m_cfgDriver.getProcessConfig(process_name, processConfig), "GetAppInfo: Failed to get ProcessConfig");

    TRY_MSG(m_cfgDriver.getStartupConfigTerminationBehavior(process_name, startupConfigName, processConfig), "GetAppInfo: Failed to get termination behavior");


    if(m_cfgDriver.getNumberOfRestartAttempts(process_name, appInfo.numberOfRestartAttempts) != StdReturnType::OK){
        log::Log(Severity::WARN, "GetAppInfo: Number of restart attempts couldn't be gathered, it will be defaulted to 0");
    }

    appInfo.isOneShot = processConfig.isOneShot;
    appInfo.isReporting = processConfig.reportsProcessState;
    if(timeouts.enterTimeoutMs >= 0)
    {
        appInfo.start_timeout = timeouts.enterTimeoutMs;
    }

    if(timeouts.exitTimeoutMs >= 0)
    {
        appInfo.stop_timeout = timeouts.exitTimeoutMs;
    }

    uint32_t exeError;
    TRY_MSG(m_cfgDriver.getStartupConfigExecutionError(process_name, startupConfigName, exeError), "GetAppInfo: Failed to get processExecutionError");

    appInfo.executionError = exeError;

    return StdReturnType::OK;
}

StdReturnType ConfigGetter::GetStaticAttr(const cfgldr::IConfigLoaderDriver::ShortName& process_name, utils::ProcessStaticAttributes& attributes, const cfgldr::IConfigLoaderDriver::ShortName& startupConfigName)
{

    cfgldr::ProcessConfig processConfig;
    IConfigLoaderDriver::ShortNames startupConfigShortnames;
    IConfigLoaderDriver::EnvVars envVars;
    IConfigLoaderDriver::Options options;
    utils::vector<char*, utils::MAX_ENV_VARIABLES> EnvInternal;
    utils::vector<char*, utils::MAX_ARGUMENTS> OptInternal;
    LOCK(s_configMutex, "ConfigGetter::GetStaticAttr - s_configMutex acquisition failed.", StdReturnType::FATAL_ERROR);

    TRY_MSG(m_cfgDriver.getProcessConfig(process_name, processConfig), "GetStaticAttr:Failed to get ProcessConfig");
    TRY_MSG(m_cfgDriver.getStartupConfigEnvVars(process_name.AsStr(),
                        startupConfigName.AsStr(), envVars), "GetStaticAttr: Failed to get Env var");
    TRY_MSG(m_cfgDriver.getStartupConfigOptions(process_name.AsStr(),
                        startupConfigName.AsStr(), options), "GetStaticAttr: Failed to get Options");


    bool hasProcessIdentifierAlready = false;
    uint32_t pidentifierLength = strlen(utils::PROCESS_IDENTIFIER_ENV_VAR);

    for(auto env : envVars){
        if(env.Len() >= pidentifierLength){
            IConfigLoaderDriver::EnvVar tmp;
            TRY_MSG(tmp.TrySetNonEmptyStr(env), "GetStaticAttr: Failed to set string");

            TRY_MSG(tmp.TryTruncate(pidentifierLength), "GetStaticAttr: Failed to truncate string");
            if(tmp.Eq(utils::PROCESS_IDENTIFIER_ENV_VAR)){
                hasProcessIdentifierAlready = true;
                break;
            }
        }
    }

    //update execName, execPath, envVars,envCount, execArgv ,argvCount
    TRY_MSG(attributes.execName.TrySetStr(processConfig.exeName), "GetStaticAttr: Failed to set exeName");
    TRY_MSG(attributes.execPath.TrySetStr(processConfig.exeArPath),"GetStaticAttr: Failed to set exeArPath");

    //to be pushed to the env var vector, env vars like logtrace parameters and exeversion need to bw in key=value format
    const char* const formatStr = "%s=%s";

    utils::String<utils::MAX_LENGTH_OF_PATH>processIdentifierString;
    TRY(processIdentifierString.TryPrintInto(formatStr, utils::PROCESS_IDENTIFIER_ENV_VAR, process_name.AsStr()));

    utils::String<utils::MAX_LENGTH_OF_PATH>exeVersionString;
    TRY(exeVersionString.TryPrintInto(formatStr, utils::EXECUTABLE_VERSION_ENV_VAR, processConfig.exeVersion.AsStr()));

    //envVar first entry is the exename
    if(!hasProcessIdentifierAlready){
        TRY_MSG(EnvInternal.try_push_back(const_cast<char*>(processIdentifierString.AsStr())),"GetStaticAttr: failed to add exename to envvar");
    }

    TRY_MSG(EnvInternal.try_push_back(const_cast<char*>(exeVersionString.AsStr())), "GetStaticAttr: failed to push exeversion");

    for(uint32_t env=0U; env< envVars.size(); env++)
    {
        TRY_MSG(EnvInternal.try_push_back(const_cast<char*>(envVars[env].AsStr())),"GetStaticAttr: Failed to push envVar");
    }

    attributes.execEnvVars = EnvInternal.data();
    attributes.envCount = EnvInternal.size();

    //First arg should be executable path

    if(attributes.execPath.IsEmpty())
    {
        log::Log(Severity::ERROR, "GetStaticAttr : execpath is empty");
        return StdReturnType::GENERAL_ERROR;
    }

    // improve return value handling.
    static_cast<void>(OptInternal.try_push_back(const_cast<char*>(attributes.execPath.AsStr())));

    for(uint32_t opt = 0U; opt<options.size(); opt++)
    {
        TRY_MSG(OptInternal.try_push_back(const_cast<char*>(options[opt].AsStr())), "GetStaticAttr:Failed to push Args");
    }

    attributes.execArgv = OptInternal.data();
    attributes.argvCount = options.size() + 1;

    //ExecInstanceAttr
    //cpumask and qnx_secpol_type
    if(0U != processConfig.coreMask)
    {
        TRY(attributes.execInstAttrinfo.set_cpumask(processConfig.coreMask));
    }

    if (!processConfig.secPolTypeName.IsEmpty())
    {
        TRY(attributes.execInstAttrinfo.set_qnx_secpol_type(
                                processConfig.secPolTypeName.AsStr()));
    }
    //execCwd
    char const format[3] = "%s";
    char buf[utils::MAX_LENGTH_OF_PATH];

    char* const lastSlash = strrchr(const_cast<char*>(attributes.execPath.AsStr()), static_cast<int>('/'));

    // Find the last slash in the path of the application instance
    if (nullptr == lastSlash)
    {
        log::Log(Severity::ERROR, "GetStaticAttr : Error while getting last slash");
        return StdReturnType::GENERAL_ERROR;
    }

    // Get the size of the path without the executable
    size_t const pathLengthNoExec = utils::GetPtrDiffUnsigned(lastSlash, attributes.execPath.AsStr()) + 1U;

    // Copy path without executable into out parameter for working directory
    if (snprintf(buf, pathLengthNoExec, format, attributes.execPath.AsStr()) < 0)
    {
        log::Log(Severity::ERROR, "GetStaticAttr : Error while copying path");
        return StdReturnType::GENERAL_ERROR;
    }
    TRY_MSG(attributes.execCwd.TrySetNonEmptyStr(buf), "GetStaticAttr: Failed to push cwd");

    //credentials
    attributes.execInstAttrinfo.set_credentials(processConfig.uid, processConfig.gid);
    for(auto sgroup: processConfig.sgids)
    {
        TRY_MSG(attributes.execInstAttrinfo.push_supplementary_group(sgroup),"GetStaticAttr: Failed to push Supplementary group");
    }

    //sched_param
    cfgldr::Scheduling scheduling;
    TRY_MSG(m_cfgDriver.getStartupConfigScheduling(process_name, startupConfigName,scheduling), "GetStaticAttr: Failed to get scheduling");

    if((scheduling.isSetPolicy) && (scheduling.isSetPrio))
    {
        TRY(attributes.execInstAttrinfo.set_sched(scheduling.policy, scheduling.prio));
    }

    //limits
    IConfigLoaderDriver::Limits limits;
    TRY_MSG(m_cfgDriver.getStartupConfigLimits(process_name,startupConfigName,limits), "GetStaticAttr: Failed to get limits");

    if(limits.heap >= 0)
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
    if (limits.cpu >= 0) //SWS_EM_02103
    {
        utils::ProcessLimit plimit_cpu(utils::ProcessLimit::LimitType::CPU, limits.cpu);
        TRY_MSG(attributes.execInstAttrinfo.SetProcessLimit(plimit_cpu), "GetStaticAttr: Failed to set cpu limit");
    }

    return StdReturnType::OK;
}
}//namespace cfgldr
}//namespace exm
