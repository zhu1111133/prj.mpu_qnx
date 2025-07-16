//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      Instance.cpp
/// @brief     class to hold Instance Implementation
/// @author

#include <grp.h>
#include <pwd.h>
#include <sys/types.h>

#include "utils/c/errno.hpp" //wrapper to prevent direct inclusion of libc headers

#include "ldr/Arguments.hpp"
#include "ldr/LoaderDependency.hpp"
#include "../inc/ldr/Instance.hpp"
#include "ldr/LoaderConfig.hpp"
#include "log/Debug.hpp"
#include "utils/EnVariables.hpp"
#include "utils/String.hpp"


namespace exm
{
namespace ldr
{
/*! \fn        Instance::Instance
 *
 *    <B>Description</B>
 *    - Constructor for an instance, Initializes members to initial values
 */
Instance::Instance()
    : InstanceIf()
    , appInfo()
    , approle(utils::AppRole())
    , state_machine()
    , dbid(-1)
    , instance_name()
    , dependency_array()
    , resolver_types()
    , resolvers()
    , dependencies_cnt(0U)
    , resolver_cnt(0U)
    , registeredFuncGroup(FuncGroupId::INVALID)
    , registeredStates()
    , registeredStatesCount(0U)
{
    // empty strings
    instance_name[0] = '\0';
    appInfo.start_timeout = DEFAULT_PROCESS_ENTER_TIMEOUT_MS;
    appInfo.stop_timeout = DEFAULT_PROCESS_EXIT_TIMEOUT_MS;
    appInfo.numberOfRestartAttempts = 0;
}

///   @param[in]   name_ = name of the instance
///   @param[in]   path_ = installation path of the instance
///   @retval  0 = success <BR>
///           -1 = failed
int32_t Instance::init(const char* const name_, const char* const path_)
{
    /* validations */

    if ((nullptr == name_) || (nullptr == path_))
    {
        return -1;
    }
    const size_t name_len = strnlen(name_, (INSTANCE_NAME_SIZE + 1U));
    if ((name_len > INSTANCE_NAME_SIZE) || (name_len == 0U))
    {
        return -1;
    }
    else
    {
        DEBUG_INFO_F(
            "instance_name=%p, name_=%p",
            instance_name,
            name_); // PRQA S 3842 # Macro is mapped to certified QNX API that is expected to check
                    // for NULL-pointer and end of string delimiter.
        char* const pinst_name = instance_name;
        (void)strncpy(pinst_name, name_, INSTANCE_NAME_SIZE); //PRQA S 4127# no explicit check required for std lib function(copy)
        instance_name[INSTANCE_NAME_SIZE] = '\0';
    }

    /* Adding executable name to args array */
    if (arguments.add_arg(path_) < 0)
    {
        return -1;
    }

    const char* const format = "%s=%s";
    utils::String<ARG_ENV_SIZE> processId;

    if (processId.TryPrintInto(format, utils::PROCESS_IDENTIFIER_ENV_VAR, name_) != StdReturnType::OK)
    {
        return -1;
    }

    // Adding Process identifier to env array
    if (envars.add_env(processId.AsStr()) < 0)
    {
        return -1;
    }

    // This will read out the scheduling attributes of the current thread
    // and set them as default. Therefore it is crucial, that the default exm
    // policy is already set before the process installation!
    if(instattr.set_sched_default() != StdReturnType::OK)
    {
        return -1;
    }

    return 0;
}

bool Instance::does_dependency_exist(InstanceIf* inst)
{
    Instance* instance = static_cast<Instance*>(inst);
    ldr::id_t id = instance->get_dbid();

    for (uint32_t i = 0U; i < dependencies_cnt; i++)
    {
        if (dependency_array[i].get_id() == id)
        {
            return true;
        }
    }
    return false;
}

int8_t Instance::add_dependency(InstanceIf* inst, const Dependency::Type type)
{
    Instance* instance = static_cast<Instance*>(inst);

    // check if the dependency list is full or if a null pointer was passed
    if ((dependencies_cnt >= DEPENDENCY_MAX) || (nullptr == instance))
    {
        return -1;
    }

    // we won't allow a TERMINATED dependency to a Process that isn't "one shot"
    if ((Dependency::Type::TERMINATED == type) && (!instance->appInfo.isOneShot))
    {
        log::Log(Severity::ERROR, "A terminated dependency that is not oneshot is not allowed!");
        return -1;
    }

    if (dependency_array[dependencies_cnt].init(instance->get_dbid(), type) < 0)
    {
        return -1;
    }

    if (instance->add_resolver(dbid, type) < 0)
    {
        return -1;
    }

    dependencies_cnt++;

    return 0;
}

StdReturnType Instance::addEnVar(const char* key, const char* value)
{
    const char* const format = "%s=%s";
    utils::String<ARG_ENV_SIZE> env_var;

    if ((key == nullptr) || (value == nullptr) || (strlen(key) == 0))
    {
        return StdReturnType::GENERAL_ERROR;
    }

    TRY(env_var.TryPrintInto(format, key, value));

    if (envars.add_env(env_var.AsStr()) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

int8_t Instance::add_resolver(id_t ins_id, Dependency::Type type)
{
    if (INVALID_ID == ins_id)
    {
        return -1;
    }
    /* check if the dependency list is full */
    else if (resolver_cnt >= RESOLVER_MAX)
    {
        return -1;
    }

    resolver_types[resolver_cnt] = type;
    resolvers[resolver_cnt] = ins_id;

    resolver_cnt++;

    return 0;
}

Dependency& Instance::get_dependency(uint32_t deps_idx) { return dependency_array[deps_idx]; }

void Instance::resetAllFields(){
    instance_name[0] = '\0';
    approle = utils::AppRole();
    dbid = -1;
    dependencies_cnt = 0U;
    resolver_cnt = 0U;
    registeredFuncGroup = FuncGroupId::INVALID;
    registeredStatesCount = 0U;
}


/*! \fn           Instance::setTimeout
 *  \param        startTimeout - entry timeout of application
 *  \param        stopTimeout - exit timeout of application
 *  \return       void
 *
 *    <B>Description</B>
 *    - Setting application start and stop timeout
 */
void Instance::setTimeout(const uint32_t startTimeout, const uint32_t stopTimeout)
{
    appInfo.start_timeout = startTimeout;
    appInfo.stop_timeout = stopTimeout;
}

bool Instance::IsFgStateRegistered(const FuncGroupStateId stateId, int32_t* index)
{
    for(uint32_t i = 0; i < registeredStatesCount; ++i)
    {
        if(registeredStates[i] == stateId)
        {
            if(index != nullptr)
            {
                *index = i;
            }
            return true;
        }
    }
    return false;
}

int32_t Instance::RemoveFromFunctionGroupState(FuncGroupId fgId, FuncGroupStateId stateId)
{
    if (FuncGroupId::INVALID == fgId)
    {
        return -1;
    }
    if (FuncGroupId::INVALID == registeredFuncGroup)
    {
        registeredFuncGroup = fgId;
    }
    else
    {
        if (registeredFuncGroup != fgId)
        {
            return -1;
        }
    }

    int32_t index = 0;
    if(IsFgStateRegistered(stateId, &index))
    {
        // shift all states to left
        for(uint32_t i = index; i < registeredStatesCount - 1; ++i)
        {
            registeredStates[i] = registeredStates[i + 1];
        }
        --registeredStatesCount;
    } else {
        return -1;
    }

    return 0;
}

int32_t Instance::AddToFunctionGroupState(const FuncGroupId fgId, const FuncGroupStateId stateId)
{
    if (FuncGroupId::INVALID == fgId)
    {
        return -1;
    }
    if (FuncGroupId::INVALID == registeredFuncGroup)
    {
        registeredFuncGroup = fgId;
    }
    else
    {
        if (registeredFuncGroup != fgId)
        {
            return -1;
        }
    }
    if (registeredStatesCount >= MAX_FG_STATES_PER_APPLICATION)
    {
        return -1;
    }
    if (FuncGroupStateId::INVALID == stateId)
    {
        return -1;
    }

    if(!IsFgStateRegistered(stateId))
    {
        registeredStates[registeredStatesCount] = stateId;
        registeredStatesCount++;
    } else {
        // app was already in this state, nothing new
        // simply ignore state addition
    }

    return 0;
}

int32_t Instance::RegisterFgStates(IAppInstanceFuncGroupRegistration* fgRegister)
{
    for (uint32_t i = 0U; (fgRegister != nullptr) && (i < registeredStatesCount); i++)
    {
        StdReturnType result = fgRegister->AddApplicationToState(
            registeredFuncGroup, registeredStates[i], app_inst_id::FromId(dbid));
        if (result != StdReturnType::OK)
        {
            return -1;
        }
    }
    return 0;
}

int32_t Instance::UnregisterFgStates(IAppInstanceFuncGroupRegistration* fgRegister)
{
    for (uint32_t i = 0U; (fgRegister != nullptr) && (i < registeredStatesCount); i++)
    {
        StdReturnType result = fgRegister->RemoveApplicationFromState(
            registeredFuncGroup, registeredStates[i], app_inst_id::FromId(dbid));
        if (result != StdReturnType::OK)
        {
            return -1;
        }
    }
    return 0;
}

FuncGroupId Instance::GetRegisteredFuncGroup() { return registeredFuncGroup; }

id_t Instance::get_resolver_id(uint32_t idx)
{
    if (idx >= resolver_cnt)
    {
        return INVALID_ID;
    }

    return resolvers[idx];
}

int8_t Instance::get_resolver_type(uint32_t idx, Dependency::Type& type)
{
    if (idx >= resolver_cnt)
    {
        return -1;
    }

    type = resolver_types[idx];

    return 0;
}

void Instance::setCredentials(const uid_t uid, const gid_t gid)
{
    instattr.set_credentials(uid, gid);
}

StdReturnType Instance::SetResourceGroup(const ResourceGroupId resGrpId)
{
    return instattr.SetResourceGroup(resGrpId);
}

StdReturnType Instance::set_qnx_secpol_type(const char* const secpol_type_name_)
{
    return instattr.set_qnx_secpol_type(secpol_type_name_);
}

int32_t Instance::setCredentialsByName(const char* const p_user_name, const char* const p_group_name)
{
    if (StdReturnType::OK != stdSetCredentials(p_user_name, p_group_name))
    {
        return -1;
    }

    return 0;
}

StdReturnType Instance::pushSupplementaryGroup(const gid_t gid)
{
    return instattr.push_supplementary_group(gid);
}

StdReturnType Instance::translateUserName(const utils::String<NAME_SIZE>& user_name, uid_t& uid)
{
    // Read out the user data
    struct passwd* const p_user_data = getpwnam(user_name.AsStr());
    if (p_user_data == nullptr)
    {
        log::Log(Severity::ERROR,  // PRQA S 3842 # Macro is mapped to certified QNX API, that is expected to
                       // check for NULL-pointer and end of string delimiter.
            "setCredentials - call to getpwnam for user name %s failed with error %s",
            user_name.AsStr(),
            strerror(errno));
        return StdReturnType::GENERAL_ERROR;
    }
    else
    {
        DEBUG_INFO_F(
            "setCredentials - found user name %s",
            user_name.AsStr()); // PRQA S 3842 # Macro is mapped to certified QNX API, that is expected to
                                // check for NULL-pointer and end of string delimiter.
    }

    uid = p_user_data->pw_uid;

    return StdReturnType::OK;
}

StdReturnType Instance::translateGroupName(const utils::String<NAME_SIZE>& group_name, gid_t& gid)
{
    // Retrieve the group data
    // Note: it is not necessary to verify that the user is a member of the group
    struct group* const p_group_data = getgrnam(group_name.AsStr());
    if (p_group_data == nullptr)
    {
        log::Log(Severity::ERROR,  // PRQA S 3842 # Macro is mapped to certified QNX API, that is expected to
                       // check for NULL-pointer and end of string delimiter.
            "setCredentials - call to getgrnam for group name %s failed with error %s",
            group_name.AsStr(),
            strerror(errno));
        return StdReturnType::GENERAL_ERROR;
    }
    else
    {
        DEBUG_INFO_F(
            "setCredentials - found group name %s",
            group_name.AsStr()); // PRQA S 3842 # Macro is mapped to certified QNX API, that is expected
                                 // to check for NULL-pointer and end of string delimiter.
    }
    gid = p_group_data->gr_gid;

    return StdReturnType::OK;
}

StdReturnType Instance::stdGetGroupList(const utils::String<NAME_SIZE>& user_name, const gid_t& gid, gid_t* groupList, Integer& ngroups)
{
    if (sysconf(_SC_NGROUPS_MAX) < static_cast<Longint>(SUPPLEMENTARY_GROUPS_MAX))
    {
        log::Log(Severity::ERROR,
            "setCredentials - configured maximum number of groups (=%d) is larger than the number of groups permitted by the system (=%d)",
            static_cast<Integer>(SUPPLEMENTARY_GROUPS_MAX),
            static_cast<Integer>(sysconf(_SC_NGROUPS_MAX)));
        return StdReturnType::GENERAL_ERROR;
    }

    ngroups = static_cast<Integer>(SUPPLEMENTARY_GROUPS_MAX);

    if (-1 == getgrouplist(user_name.AsStr(), gid, groupList, &ngroups))
    {
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

ResourceGroupId Instance::GetResourceGroupId()
{
    return instattr.GetResourceGroupId();
}

StdReturnType Instance::stdSetCredentials(const char* p_user_name, const char* p_group_name)
{
    utils::String<NAME_SIZE> user_name;
    utils::String<NAME_SIZE> group_name;

    TRY(user_name.TrySetNonEmptyStr(p_user_name));
    TRY(group_name.TrySetNonEmptyStr(p_group_name));

    uid_t uid = 0;
    TRY(translateUserName(user_name, uid));
    gid_t gid = 0;
    TRY(translateGroupName(group_name, gid));

    Integer ngroups = static_cast<Integer>(SUPPLEMENTARY_GROUPS_MAX);
    gid_t glist[SUPPLEMENTARY_GROUPS_MAX]; // PRQA S 2410 # Array needed, as ExM is not
                                           // allowed to use the C++ STL library

    TRY(stdGetGroupList(user_name, gid, glist, ngroups)); //PRQA S 4127 #No further check required for arguments with TRY statement

    TRY(instattr.set_credentials(uid, gid, ngroups, glist));

    return StdReturnType::OK;
}

StdReturnType Instance::SetProcessLimit(const utils::ProcessLimit& plimit)
{
    return instattr.SetProcessLimit(plimit);
}

StdReturnType Instance::SetCurrentStartupConfiguration(cfgldr::IConfigLoaderDriver::ShortName configuration)
{
    currentStartupConfigurationName = configuration;
    return StdReturnType::OK;
}

StdReturnType Instance::AddStartupConfiguration(cfgldr::IConfigLoaderDriver::PStartupConfiguration& configuration)
{
    return startupConfigurations.try_push_back(configuration);
}

StdReturnType Instance::GetStartupConfigurationNameFromState(cfgldr::IConfigLoaderDriver::ShortName state, cfgldr::IConfigLoaderDriver::ShortName& configurationName)
{
    for(auto configuration : startupConfigurations)
    {
        for(auto cstate : configuration.states)
        {
            if(cstate.Eq(state))
            {
                configurationName = configuration.configurationName;
                return StdReturnType::OK;
            }
        }
    }
    return StdReturnType::GENERAL_ERROR;
}

StdReturnType Instance::SetCurrentState(FuncGroupStateId state)
{
    currentState = state;
    return StdReturnType::OK;
}

FuncGroupStateId Instance::GetStateId()
{
    return currentState;
}

bool Instance::isInstalled()
{
    InstanceState state = state_machine.get_state();

    if (InstanceState::INSTALLED == state)
    {
        return true;
    }

    return false;
}

StdReturnType Instance::SetProcessExecutionError(const uint32_t& executionError)
{
    appInfo.executionError = executionError;
    return StdReturnType::OK;
}

uint32_t Instance::GetNumberOfRestartAttempts()
{
    return appInfo.numberOfRestartAttempts;
}

void Instance::SetNumberOfRestartAttempts(uint32_t value)
{
    appInfo.numberOfRestartAttempts = value;
}

}
}
