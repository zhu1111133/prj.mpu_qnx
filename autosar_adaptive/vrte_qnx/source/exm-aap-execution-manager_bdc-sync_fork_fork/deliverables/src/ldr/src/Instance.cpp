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

/// @file      Instance.cpp
/// @brief     class to hold Instance Implementation
/// @author

#include <grp.h>
#include <pwd.h>
#include <sys/types.h>

#include "../inc/ldr/Instance.hpp"
#include "ara/core/string.h"
#include "ldr/Arguments.hpp"
#include "ldr/LoaderConfig.hpp"
#include "ldr/LoaderDependency.hpp"
#include "log/Debug.hpp"
#include "utils/Credentials.hpp"
#include "utils/EnVariables.hpp"
#include "utils/String.hpp"
#include "utils/c/errno.hpp" //wrapper to prevent direct inclusion of libc headers
#include "log/ILog.hpp"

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
        : InstanceIf(),
          appInfo(),
          approle(utils::AppRole()),
          state_machine(),
          dbid(-1),
          instance_name(),
          dependency_array(),
          resolver_types(),
          resolvers(),
          dependencies_cnt(0U),
          resolver_cnt(0U),
          registeredFuncGroup(FuncGroupId::INVALID),
          registeredStates(),
          registeredStatesCount(0U),
          currentState(),
          currentStartupConfigurationName(),
          startupConfigurations(),
          m_moreThanOneFGflag(false)
{
    // empty strings
    instance_name[0] = '\0';
    appInfo.start_timeout = DEFAULT_PROCESS_ENTER_TIMEOUT_MS;
    appInfo.stop_timeout = DEFAULT_PROCESS_EXIT_TIMEOUT_MS;
    appInfo.numberOfRestartAttempts = 0U;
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
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("instance_name=%s, name_=%s", instance_name, name_));

        DEBUG_DEBUG_F(log_message.AsStr()); // PRQA S 3842 # Macro is mapped to certified QNX API that is expected to check
                                            // for NULL-pointer and end of string delimiter.
        char* const pinst_name = instance_name;
        (void)strncpy(pinst_name, name_, INSTANCE_NAME_SIZE); // PRQA S 4127# no explicit check required for std lib function(copy)
        instance_name[INSTANCE_NAME_SIZE] = '\0';
    }

    /* Adding executable name to args array */
    if (arguments.add_arg(path_) < 0)
    {
        return -1;
    }

    const char* const format = "%s=%s";
    utils::String<ARG_ENV_SIZE> processId;

// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as TryPrintInto cannot be forced to fail. Uncovered route is reviewed that it matches design>
    #    pragma CTC SKIP
    #endif

    if (processId.TryPrintInto(format, utils::PROCESS_IDENTIFIER_ENV_VAR, name_) != StdReturnType::OK)
    {
        return -1;
    }

    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
// clang-format on

// This will read out the scheduling attributes of the current thread
// and set them as default. Therefore it is crucial, that the default exm
// policy is already set before the process installation!

// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as set_sched_default cannot be forced to fail. Uncovered route is reviewed that it matches design>
    #    pragma CTC SKIP
    #endif

    if (instattr.set_sched_default() != StdReturnType::OK)
    {
        return -1;
    }
    
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on

    log::Log(Severity::CT_DEBUG, "Instance::init successfully executed");
    return 0;
}

bool Instance::does_dependency_exist(InstanceIf* const& inst)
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

    log::Log(Severity::CT_DEBUG, "Instance::does_dependency_exist returns false");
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

    log::Log(Severity::CT_DEBUG, "Instance::add_dependency - dependency successfully added");
    return 0;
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

Dependency& Instance::get_dependency(uint32_t deps_idx)
{
    log::Log(Severity::CT_DEBUG, "Instance::get_dependency successfully executed");
    return dependency_array[deps_idx];
}

void Instance::resetAllFields()
{
    instance_name[0] = '\0';
    approle = utils::AppRole();
    dbid = -1;
    dependencies_cnt = 0U;
    resolver_cnt = 0U;
    registeredFuncGroup = FuncGroupId::INVALID;
    registeredStatesCount = 0U;
    m_moreThanOneFGflag = false;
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
    log::Log(Severity::CT_DEBUG, "Successfully Instance::setTimeout");
}

bool Instance::IsFgStateRegistered(const FuncGroupStateId stateId, int32_t* index)
{
    for (uint32_t i = 0U; i < registeredStatesCount; ++i)
    {
        if (registeredStates[i] == stateId)
        {
            if (index != nullptr)
            {
                *index = static_cast<int32_t>(i);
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
    if (IsFgStateRegistered(stateId, &index))
    {
        // shift all states to left
        for (uint32_t i = static_cast<uint32_t>(index); i < registeredStatesCount - 1U; ++i)
        {
            registeredStates[i] = registeredStates[i + 1U];
        }
        --registeredStatesCount;
    }
    else
    {
        return -1;
    }
    log::Log(Severity::CT_DEBUG, "Instance::RemoveFromFunctionGroupState successfully executed");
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
            log::Log(Severity::ERROR, "AddToFunctionGroupState - assigned to more than one FG");
            m_moreThanOneFGflag = true;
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

    if (!IsFgStateRegistered(stateId))
    {
        registeredStates[registeredStatesCount] = stateId;
        registeredStatesCount++;
    }
    else
    {
        // app was already in this state, nothing new
        // simply ignore state addition
    }

    log::Log(Severity::CT_DEBUG, "Instance::AddToFunctionGroupState - successfully added ");
    return 0;
}

int32_t Instance::RegisterFgStates(IAppInstanceFuncGroupRegistration* fgRegister)
{
    for (uint32_t i = 0U; (fgRegister != nullptr) && (i < registeredStatesCount); i++)
    {
        StdReturnType result = fgRegister->AddApplicationToState(registeredFuncGroup, registeredStates[i], app_inst_id::FromId(dbid));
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
        StdReturnType result = fgRegister->RemoveApplicationFromState(registeredFuncGroup, registeredStates[i], app_inst_id::FromId(dbid));
        if (result != StdReturnType::OK)
        {
            return -1;
        }
    }
    return 0;
}

int32_t Instance::AllClearregisterFgStates(IAppInstanceFuncGroupRegistration& fgRegister)
{
    StdReturnType result = fgRegister.AllRemoveApplicationFromState(app_inst_id::FromId(dbid));
    if (result != StdReturnType::OK)
    {
        return -1;
    }
    return 0;
}

FuncGroupId Instance::GetRegisteredFuncGroup()
{
    return registeredFuncGroup;
}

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
    log::Log(Severity::CT_DEBUG, "Successfully Instance::setCredentials");
}

StdReturnType Instance::SetResourceGroup(const ResourceGroupId resGrpId)
{
    return instattr.SetResourceGroup(resGrpId);
}

StdReturnType Instance::set_qnx_secpol_type(const char* const secpol_type_name_)
{
    log::Log(Severity::CT_DEBUG, "Successfully Instance::set_qnx_secpol_type");
    return instattr.set_qnx_secpol_type(secpol_type_name_);
}

StdReturnType Instance::pushSupplementaryGroup(const gid_t gid)
{
    log::Log(Severity::CT_DEBUG, "Successfully Instance::pushSupplementaryGroup");
    return instattr.push_supplementary_group(gid);
}

ResourceGroupId Instance::GetResourceGroupId()
{
    return instattr.GetResourceGroupId();
}

StdReturnType Instance::SetProcessLimit(const utils::ProcessLimit& plimit)
{
    log::Log(Severity::CT_DEBUG, "Successfully Instance::SetProcessLimit");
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

void Instance::ClearStartupConfiguration()
{
    startupConfigurations.clear();
    approle = utils::AppRole();
    dependencies_cnt = 0U;
    resolver_cnt = 0U;
    registeredFuncGroup = FuncGroupId::INVALID;
    registeredStatesCount = 0U;
    m_moreThanOneFGflag = false;
    arguments.clear_arg();
    instattr.clear_supplementary_group();
    instattr.clear_qnx_secpol_type();
    instattr.clear_cpumask();
#ifdef __QNX__
    instattr.set_credentials(0, 0);
#else // Linux
    instattr.set_credentials(0U, 0U);
#endif
    instattr.ClearProcessLimit();
    appInfo.isReporting = true;
    appInfo.isOneShot = false;
    appInfo.start_timeout = DEFAULT_PROCESS_ENTER_TIMEOUT_MS;
    appInfo.stop_timeout = DEFAULT_PROCESS_EXIT_TIMEOUT_MS;
    appInfo.numberOfRestartAttempts = 0U;
    appInfo.executionError = 1U;
}

StdReturnType
Instance::GetStartupConfigurationNameFromState(const FuncGroupStateId stateId, cfgldr::IConfigLoaderDriver::ShortName& configurationName)
{
    // coverity[STACK_USE] I have  confirmed that the stack size does not exceed 256 KB, so there's no problem.
    for (auto configuration : startupConfigurations)
    {
        for (auto cstateId : configuration.statesId)
        {
            if (cstateId == stateId)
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
        log::Log(Severity::CT_DEBUG, "Instance::isInstalled - Instance is installed");
        return true;
    }

    return false;
}

StdReturnType Instance::SetProcessExecutionError(const uint32_t& executionError)
{
    appInfo.executionError = executionError;
    log::Log(Severity::CT_DEBUG, "Successfully Instance::SetProcessExecutionError");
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

} // namespace ldr
} // namespace exm
