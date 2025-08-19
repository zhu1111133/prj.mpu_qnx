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

/// @file        ManifestFrontEndStandalone.cpp
/// @brief       ManifestFrontEnd class implementation
/// @copyright   2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author

#include "mfe/ManifestFrontEnd.hpp"

#include <libgen.h>
#include <unistd.h>
#include "utils/Array.hpp"
#include "utils/ProcessStaticAttributes.hpp"

namespace exm
{
namespace mfe
{

/// @brief Installing Instance
/// @param[in]  ins_ref   Reference to Instance object
/// @return
/// @retval  0  success
/// @retval -1 failed

StdReturnType ManifestFrontEnd::install_instance(ldr::Instance& ins_ref)
{
    const AppInstId appId =
            static_cast<AppInstId>(ins_ref.get_dbid()); // PRQA S 3013
                                                        // # The enum is used as a type safe integer. We evaluated
                                                        // different options, such as storing the integer in a class. However we
                                                        // would need the class to be fully constexpr compatible, as we need the
                                                        // associated constants such as INVALID and co. to be compile time
                                                        // evaluated, as otherwise we have a race between the global constructors at
                                                        // runtime. However making the class fully constexpr compatible makes gcc
                                                        // consider the class to be an aggregate type. There however is an arcane
                                                        // flag in gcc called -Waggregate-return which was meant to forbid returning
                                                        // structs from functions in legacy C. gcc however marks modern C++
                                                        // aggregates the exact same way and thus if you have that flag set, it
                                                        // accidentally fires. Therefore the best solution for now is to simply keep
                                                        // the enum.
    StdReturnType ret = StdReturnType::OK;
    StdReturnType rv = db.instance_init(ins_ref.get_dbid(), &fgData);
    (void)fgData;

    if (StdReturnType::OK == rv)
    {
        log::AppLog(Severity::INFO, appId, "Installed");
    }
    else
    {
        log::AppLog(Severity::INFO, appId, "Could not install");
        ret = StdReturnType::GENERAL_ERROR;
    }

    return ret;
}

StdReturnType ManifestFrontEnd::InitMachineFG()
{
    return fgData.InitMachineFGData();
}

StdReturnType ManifestFrontEnd::uninstall_instance(ldr::Instance& ins_ref)
{
    const AppInstId appId =
            static_cast<AppInstId>(ins_ref.get_dbid()); // PRQA S 3013
                                                        // # The enum is used as a type safe integer. We evaluated
                                                        // different options, such as storing the integer in a class. However we
                                                        // would need the class to be fully constexpr compatible, as we need the
                                                        // associated constants such as INVALID and co. to be compile time
                                                        // evaluated, as otherwise we have a race between the global constructors at
                                                        // runtime. However making the class fully constexpr compatible makes gcc
                                                        // consider the class to be an aggregate type. There however is an arcane
                                                        // flag in gcc called -Waggregate-return which was meant to forbid returning
                                                        // structs from functions in legacy C. gcc however marks modern C++
                                                        // aggregates the exact same way and thus if you have that flag set, it
                                                        // accidentally fires. Therefore the best solution for now is to simply keep
                                                        // the enum.
    StdReturnType ret = StdReturnType::OK;
    StdReturnType rv = db.instance_remove(ins_ref.get_dbid(), &fgData);
    (void)fgData;

    if (StdReturnType::OK == rv)
    {
        log::Log(Severity::INFO, "Uninstalled Process");
    }
    else
    {
        log::AppLog(Severity::INFO, appId, "Could not uninstall");
        ret = StdReturnType::GENERAL_ERROR;
    }

    return ret;
}

StdReturnType ManifestFrontEnd::clear_instance(ldr::Instance& ins_ref)
{
    const AppInstId appId = static_cast<AppInstId>(ins_ref.get_dbid());
    StdReturnType ret = StdReturnType::OK;
    StdReturnType rv = db.instance_clear(ins_ref.get_dbid(), &fgData);
    (void)fgData;

    if (StdReturnType::OK == rv)
    {
        log::Log(Severity::INFO, "Clear Process");
    }
    else
    {
        log::AppLog(Severity::INFO, appId, "Could not clear");
        ret = StdReturnType::GENERAL_ERROR;
    }

    return ret;
}

AppInstId ManifestFrontEnd::GetAppIDByName(const char* name)
{
    InstanceGetter& getter = inst_getter();
    AppInstId id = static_cast<AppInstId>(getter.id_by_name(name));

    if (AppInstId::INVALID == id)
    {
        return AppInstId::INVALID;
    }

    return id;
}

ldr::InstanceIf* ManifestFrontEnd::GetAppInstanceByName(const char* name)
{
    InstanceGetter& getter = inst_getter();
    ldr::id_t const id = getter.id_by_name(name);

    if (ldr::INVALID_ID == id)
    {
        return nullptr;
    }

    InstancePriv* const priv = getter.obj_by_id(id);
    if (nullptr == priv) // Not covered: We already preemptively checked for invalid instances.
    {
        return nullptr; // Not covered: We already preemptively checked for invalid instances.
    }

    return &priv->getInstance();
}

StdReturnType ManifestFrontEnd::GetListOfAppInstanceIDs(
        const FuncGroupId& id,
        const FuncGroupStateId& funcGroupStateId,
        AppInstId* const appInstIdList,
        uint32_t* appInstIdListSize,
        uint32_t appInstIdListMaxSize)
{
    return fgData.GetListOfAppInstanceIDs(id, funcGroupStateId, appInstIdList, appInstIdListSize, appInstIdListMaxSize);
}

StdReturnType ManifestFrontEnd::GetListOfFuncGroupIdsByAppId(const AppInstId& id, FuncGroupIds& funcGroupIds)
{
    // Right now, only registration at one FG is allowed.
    InstancePriv* const ins = db.instance_getter.obj_by_id(static_cast<ldr::id_t>(id));
    if (nullptr == ins)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    TRY(funcGroupIds.try_push_back(ins->staticData.GetRegisteredFuncGroup()));
    return StdReturnType::OK;
}

StdReturnType ManifestFrontEnd::GetListOfFuncGroupIds(
        FuncGroupId* const f_pFuncGroupIdList, uint32_t* f_pFuncGroupIdListSize, const uint32_t f_funcGroupIdListMaxSize)
{
    return fgData.GetListOfFuncGroupIds(f_pFuncGroupIdList, f_pFuncGroupIdListSize, f_funcGroupIdListMaxSize);
}

StdReturnType ManifestFrontEnd::GetFuncGroup(FuncGroupId funcGroupId, fga::FuncGroupArPath& funcGroupName)
{
    return fgData.GetFuncGroup(funcGroupId, funcGroupName);
}

FuncGroupId ManifestFrontEnd::GetFuncGroupId(const char* const functionGroup)
{
    return fgData.GetFuncGroupId(functionGroup);
}

StdReturnType
ManifestFrontEnd::GetFuncGroupState(FuncGroupId funcGroupId, FuncGroupStateId funcGroupStateId, fga::FuncGroupStateArPath& funcGroupState)
{
    return fgData.GetFuncGroupState(funcGroupId, funcGroupStateId, funcGroupState);
}

FuncGroupStateId
ManifestFrontEnd::GetFuncGroupStateId(FuncGroupId funcGroupId, const char funcGroupState[utils::MAXSIZE_FUNC_GROUP_OR_STATE_ARPATH])
{
    return fgData.GetFuncGroupStateId(funcGroupId, funcGroupState);
}

StdReturnType ManifestFrontEnd::GetAppDependencies(const AppInstId appId, DependenciesWithAppId& dependencies)
{
    if (appId < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    InstancePriv* ins = db.instance_getter.obj_by_id(static_cast<ldr::id_t>(appId));

    if (nullptr == ins)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    uint32_t const n_of_dependencies = ins->staticData.get_dependency_cnt();

    if (n_of_dependencies > (dependencies.capacity() - dependencies.size()))
    {
        return StdReturnType::GENERAL_ERROR;
    }

    StdReturnType rv = StdReturnType::OK;

    for (uint32_t i = 0U; i < n_of_dependencies; i++)
    {
        ldr::Dependency& dependency = ins->staticData.get_dependency(i);
        ldr::id_t const resolver_id = dependency.get_id();
        ldr::Dependency::Type const resolver_type = dependency.get_type();

        utils::Dependency<AppInstId> AplDepencency(AppInstId::INVALID, utils::DependencyType::RUNNING);

        AplDepencency.app = app_inst_id::FromId(resolver_id);

        switch (resolver_type)
        {
            case ldr::Dependency::Type::RUNNING:
            {
                AplDepencency.type = utils::DependencyType::RUNNING;
                break;
            }
            case ldr::Dependency::Type::TERMINATED:
            {
                AplDepencency.type = utils::DependencyType::TERMINATED;
                break;
            }
            default:
            {
                rv = StdReturnType::GENERAL_ERROR;
                break;
            }
        }

        // We already checked if the vector is big enough
        (void)dependencies.try_push_back(AplDepencency);
    }

    // If something went wrong we clear the dependency vector
    if (StdReturnType::OK != rv)
    {
        dependencies.clear();
    }

    return rv;
}

StdReturnType ManifestFrontEnd::GetAppResolvers(const AppInstId appId, ResolversWithAppId& resolvers)
{
    if (appId < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    InstancePriv* const ins = db.instance_getter.obj_by_id(static_cast<ldr::id_t>(appId));

    if (nullptr == ins)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    uint32_t const n_of_resolvers = ins->staticData.get_resolver_cnt();

    if (n_of_resolvers > (resolvers.capacity() - resolvers.size()))
    {
        return StdReturnType::GENERAL_ERROR;
    }

    StdReturnType rv = StdReturnType::OK;

    for (uint32_t i = 0U; i < n_of_resolvers; i++)
    {
        ldr::id_t const dependency_id = ins->staticData.get_resolver_id(i);

        ldr::Dependency::Type dependency_type = ldr::Dependency::Type::RUNNING;

        if (ins->staticData.get_resolver_type(i, dependency_type)
            < 0) // Not covered: We only iterate over inbounds indices, so it can't be out of bounds.
        {
            return StdReturnType::GENERAL_ERROR; // Not covered: We only iterate over inbounds indices, so it can't be out of bounds.
        }

        utils::Dependency<AppInstId> AplDepencency(AppInstId::INVALID, utils::DependencyType::RUNNING);

        AplDepencency.app = app_inst_id::FromId(dependency_id);

        switch (dependency_type)
        {
            case ldr::Dependency::Type::RUNNING:
            {
                AplDepencency.type = utils::DependencyType::RUNNING;
                break;
            }
            case ldr::Dependency::Type::TERMINATED:
            {
                AplDepencency.type = utils::DependencyType::TERMINATED;
                break;
            }
            default:
            {
                rv = StdReturnType::GENERAL_ERROR;
                break;
            }
        }

        // We already checked if the vector is big enough
        (void)resolvers.try_push_back(AplDepencency);
    }

    // If something went wrong we clear the resolver vector
    if (StdReturnType::OK != rv)
    {
        resolvers.clear();
    }

    return rv;
}

StdReturnType ManifestFrontEnd::GetAppInfo(const AppInstId appId, utils::ApplicationInfo& appInfo)
{
    if (appId < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    InstancePriv* const ins = db.instance_getter.obj_by_id(static_cast<ldr::id_t>(appId));

    if (nullptr == ins)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    appInfo = ins->staticData.appInfo;

    return StdReturnType::OK;
}

uint16_t ManifestFrontEnd::GetWindowSize()
{
    return resGrpData.GetWindowSize();
}

uint32_t ManifestFrontEnd::GetNumberOfResourceGroups()
{
    return resGrpData.GetNumberOfResourceGroups();
}

StdReturnType ManifestFrontEnd::GetResourceGroup(uint32_t index_value, utils::ResourceGroup& rgroup)
{
    return resGrpData.GetResourceGroup(index_value, rgroup);
}

FuncGroupId ManifestFrontEnd::FuncGroup_GetOrCreate(const char* FG_name)
{
    return fgData.FuncGroup_GetOrCreate(FG_name);
}

StdReturnType ManifestFrontEnd::FuncGroup_Remove(const char* FG_name)
{
    return fgData.FuncGroup_Remove(FG_name);
}

ResourceGroupId ManifestFrontEnd::ResourceGroup_GetOrCreate(const char* ResGrp_name)
{
    return resGrpData.ResourceGroup_GetOrCreate(ResGrp_name);
}

StdReturnType ManifestFrontEnd::ResourceGroup_SetBudget(ResourceGroupId rgid, uint8_t min_guarantee_, uint8_t max_budget_)
{
    return resGrpData.ResourceGroup_SetBudget(rgid, min_guarantee_, max_budget_);
}

StdReturnType ManifestFrontEnd::ResourceGroup_SetWindowSize(uint16_t windowSize)
{
    return resGrpData.ResourceGroup_SetWindowSize(windowSize);
}

FuncGroupStateId ManifestFrontEnd::FuncGroupState_GetOrCreate(const char* FGState_name, FuncGroupId fgid)
{
    return fgData.FuncGroupState_GetOrCreate(FGState_name, fgid);
}

StdReturnType ManifestFrontEnd::FuncGroupState_Remove(const char* FGState_name, FuncGroupId fgid)
{
    return fgData.FuncGroupState_Remove(FGState_name, fgid);
}

StdReturnType ManifestFrontEnd::GetListOfAppByRole(utils::AppRole role, AppInstIds& appInstIds)
{
    for (ldr::id_t i = 0; i < static_cast<int32_t>(mfe::MAX_INSTANCES); i++)
    {
        InstancePriv* const ins = db.instance_getter.obj_by_id(i);
        if ((nullptr != ins)
            && (ins->staticData.approle.Contains(
                    role))) // Not covered: We only iterate over inbounds indices, so it can't be out of bounds.
        {
            TRY_MSG(appInstIds.try_push_back(app_inst_id::FromId(i)), "GetListOfAppByRole() - Failed pushing application id");
        }
    }

    return StdReturnType::OK;
}

StdReturnType ManifestFrontEnd::GetFullListOfApps(AppInstIds& appInstIds)
{
    for (ldr::id_t i = 0; i < static_cast<int32_t>(mfe::MAX_INSTANCES); i++)
    {
        InstancePriv* const ins = db.instance_getter.obj_by_id(i);
        if ((nullptr != ins)
            && (ldr::InstanceState::INSTALLED == ins->staticData.state_machine.get_state())) // Not covered: We only iterate over inbounds
                                                                                             // indices, so it can't be out of bounds.
        {
            TRY_MSG(appInstIds.try_push_back(app_inst_id::FromId(i)), "GetFullListOfApps() - Failed pushing application id");
        }
    }

    return StdReturnType::OK;
}

StdReturnType ManifestFrontEnd::GetProcessName(AppInstId appId, char** processName)
{
    if (appId < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if (nullptr == processName)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    InstancePriv* const ins = db.instance_getter.obj_by_id(static_cast<id_t>(appId));

    if (nullptr == ins)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    /*Extracting executable name from path - basename() */
    *processName = ins->staticData.get_instance_name();

    /* check if the path is NULL */
    if (nullptr == *processName)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    /* check if the path is empty */
    if (0U == strnlen(*processName, 1U))
    {
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}



ldr::InstanceIf* ManifestFrontEnd::GetAppInstanceById(const ldr::id_t id)
{
    if (ldr::INVALID_ID == id)
    {
        return nullptr;
    }

    InstanceGetter& getter = inst_getter();
    InstancePriv* const priv = getter.obj_by_id(id);

    if (nullptr == priv)
    {
        return nullptr;
    }

    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("ManifestFrontEnd::GetAppInstanceById id = %d"), static_cast<Integer>(id));
    log::Log(Severity::CT_DEBUG, log_message.AsStr());
    
    return &priv->getInstance();
}

StdReturnType ManifestFrontEnd::CheckDependencyError(FuncGroupId funcGroupId, FuncGroupStateId state, AppInstId application)
{
    return fgData.CheckDependencyError(funcGroupId, state, application)
}

bool IsAssignedMoreThanOneFg(AppInstId f_appId)
{
    ldr::InstanceIf* instanceIf = GetAppInstanceById(static_cast<ldr::id_t>(f_appId));
    if (!instanceIf)
    {
        return false;
    }
    ldr::Instance* instance = static_cast<ldr::Instance*>(instanceIf);
    return instance->IsAssignedMoreThanOneFg();
}

StdReturnType ManifestFrontEnd::GetEmProcessConfig(cfgldr::EmProcessConfig& emProcessConfig)
{
    return configGetter.GetEmProcessConfig(emProcessConfig);
}

} /* namespace mfe */
} /* namespace exm */
