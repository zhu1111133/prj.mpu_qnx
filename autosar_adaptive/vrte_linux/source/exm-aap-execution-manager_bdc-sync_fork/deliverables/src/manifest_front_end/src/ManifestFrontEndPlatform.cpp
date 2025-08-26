//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file        ManifestFrontEndPlatform.cpp
/// @brief       ManifestFrontEnd class implementation
/// @copyright   Robert Bosch GmbH 2018
/// @author

#include "mfe/ManifestFrontEnd.hpp"
#include "cfgldr/ConfigGetter.hpp"
// #if (EXM_CONFIG_TYPE_ECUCFG)
// #include "cfgldr/EcuCfgUtils.hpp"
// #else
// #include "cfgldr/FlatCfgUtils.hpp"
// #endif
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
    const AppInstId appId = static_cast<AppInstId>(ins_ref.get_dbid()); // PRQA S 3013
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

StdReturnType ManifestFrontEnd::uninstall_instance(ldr::Instance& ins_ref)
{
    const AppInstId appId = static_cast<AppInstId>(ins_ref.get_dbid()); // PRQA S 3013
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
    return fgData.GetListOfAppInstanceIDs(
        id, funcGroupStateId, appInstIdList, appInstIdListSize, appInstIdListMaxSize);
}

StdReturnType ManifestFrontEnd::GetListOfFuncGroupIdsByAppId(
    const AppInstId& id,
    FuncGroupIds& funcGroupIds)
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
    FuncGroupId* const funcGroupIdList,
    uint32_t* funcGroupIdListSize,
    const uint32_t funcGroupIdListMaxSize)
{
    return fgData.GetListOfFuncGroupIds(
        funcGroupIdList, funcGroupIdListSize, funcGroupIdListMaxSize);
}

StdReturnType ManifestFrontEnd::GetFuncGroup(
    FuncGroupId funcGroupId, fga::FuncGroupName& funcGroupName)
{
    return fgData.GetFuncGroup(funcGroupId, funcGroupName);
}

FuncGroupId ManifestFrontEnd::GetFuncGroupId(const char* const functionGroup)
{
    return fgData.GetFuncGroupId(functionGroup);
}

StdReturnType ManifestFrontEnd::GetFuncGroupState(
    FuncGroupId funcGroupId,
    FuncGroupStateId funcGroupStateId,
    fga::FuncGroupStateName& funcGroupState)
{
    return fgData.GetFuncGroupState(
        funcGroupId, funcGroupStateId, funcGroupState);
}

FuncGroupStateId
ManifestFrontEnd::GetFuncGroupStateId(FuncGroupId funcGroupId, const char* const funcGroupState)
{
    return fgData.GetFuncGroupStateId(funcGroupId, funcGroupState);
}


StdReturnType ManifestFrontEnd::GetListOfFuncGroupStateIds(FuncGroupId f_funcGroupId, FuncGroupStateId* f_pFuncGroupStateIdList, uint32_t* f_pFuncGroupStateIdListSize, uint32_t f_funcGroupStateIdListMaxSize){
    return fgData.GetListOfStateIds(f_funcGroupId, f_pFuncGroupStateIdList, f_pFuncGroupStateIdListSize, f_funcGroupStateIdListMaxSize);
}

StdReturnType ManifestFrontEnd::UnlinkApplicationsFromState(FuncGroupId funcGroupId, FuncGroupStateId funcGroupStateId) {
    AppInstId appInstIdList[MAX_APPLICATIONS_PER_FG_STATE];
    uint32_t appInstIdListSize;

    TRY_MSG(GetListOfAppInstanceIDs(funcGroupId, funcGroupStateId, appInstIdList, &appInstIdListSize, MAX_APPLICATIONS_PER_FG_STATE),
            "GetListOfAppInstanceIDs : Failed to get list of application instances.");

    for(uint32_t i = 0; i < appInstIdListSize; ++i){
        AppInstId appId = appInstIdList[i];
        ldr::InstanceIf* instanceif = GetAppInstanceById(static_cast<ldr::id_t>(appId));
        ldr::Instance* instance = static_cast<ldr::Instance*>(instanceif);

        // improve return value handling.
        static_cast<void>(instance->RemoveFromFunctionGroupState(funcGroupId, funcGroupStateId));
    }

    return StdReturnType::OK;
}

StdReturnType ManifestFrontEnd::GetAppDependencies(const AppInstId appId, DependenciesWithAppId& dependencies)
{
    char* processName = nullptr;
    cfgldr::IConfigLoaderDriver::ShortName processShortName;
    cfgldr::IConfigLoaderDriver::ShortName processCurrentStartupConfigName;
    cfgldr::DependenciesWithShortName depByShortName;
    utils::Dependency<AppInstId> AplDependency(AppInstId::INVALID, utils::DependencyType::RUNNING);

    if (appId < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    TRY_MSG(GetProcessName(appId, &processName), "GetAppDependencies : Failed to get Process name");

    if(nullptr == processName)
    {
        log::Log(exm::Severity::ERROR, "GetAppDependencies : process name is null");
        return StdReturnType::GENERAL_ERROR;
    }

    TRY_MSG(processShortName.TrySetNonEmptyStr(processName), "GetAppDependencies: Failed to set the Process short name");
    TRY_MSG(GetAppCurrentStartupConfigurationName(appId, processCurrentStartupConfigName), "GetAppDependencies: Failed to get the startup configuration name");

    //first try to fetch dependencies from ecucfg
    if (StdReturnType::OK == configGetter.GetAppDependencies(processShortName, depByShortName, processCurrentStartupConfigName))
    {
        InstanceGetter& getter = inst_getter();

        for(auto dep : depByShortName)
        {
            ldr::id_t const id = getter.id_by_name(dep.app.AsStr());
            if (ldr::INVALID_ID == id)
            {
                log::Log(Severity::ERROR, "GetAppDependencies : Received AppId is invalid");
                return StdReturnType::GENERAL_ERROR;
            }
            AplDependency.app = app_inst_id::FromId(id);
            AplDependency.type = dep.type;
            TRY(dependencies.try_push_back(AplDependency));
        }
        depByShortName.clear();
        return StdReturnType::OK;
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

        AplDependency.app = app_inst_id::FromId(resolver_id);

        switch (resolver_type)
        {
            case ldr::Dependency::Type::RUNNING:
            {
                AplDependency.type = utils::DependencyType::RUNNING;
                break;
            }
            case ldr::Dependency::Type::TERMINATED:
            {
                AplDependency.type = utils::DependencyType::TERMINATED;
                break;
            }
            default:
            {
                rv = StdReturnType::GENERAL_ERROR;
                break;
            }
        }

    // We already checked if the vector is big enough
    (void)dependencies.try_push_back(AplDependency);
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
    char* processName = nullptr;
    cfgldr::IConfigLoaderDriver::ShortName processShortName;
    cfgldr::ResolversWithShortName ResByShortName;
    utils::Dependency<AppInstId> AplResolver(AppInstId::INVALID, utils::DependencyType::RUNNING);
    if (appId < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    TRY_MSG(GetProcessName(appId, &processName), "GetAppResolvers : Failed to get Process name");

    if(nullptr == processName)
    {
        log::Log(exm::Severity::ERROR, "GetAppResolvers : process name is null");
        return StdReturnType::GENERAL_ERROR;
    }

    TRY_MSG(processShortName.TrySetNonEmptyStr(processName), "GetAppResolvers: Failed to set the Process short name");

    FuncGroupId fg;
    FuncGroupStateId fgstate;
    TRY_MSG(GetProcessRegisteredFuncGroup(appId, fg), "GetAppResolvers: Failed to get funcgroup id from app");
    TRY_MSG(GetProcessState(appId, fgstate), "GetAppResolvers: Failed to get funcgroup id from app");

    cfgldr::IConfigLoaderDriver::ShortName fgName;
    cfgldr::IConfigLoaderDriver::ShortName fgstateName;

    bool staticRead = false;

    if(!((GetFuncGroup(fg, fgName) == StdReturnType::OK) &&
         (GetFuncGroupState(fg, fgstate, fgstateName) == StdReturnType::OK))){
            staticRead = true;
    }

    //first try to fetch Resolvers from ecucfg
    if ((StdReturnType::OK == configGetter.GetAppResolvers(processShortName, ResByShortName, fgName, fgstateName)) && !staticRead)
    {
        InstanceGetter& getter = inst_getter();
        for(auto res : ResByShortName)
        {
            ldr::id_t const id = getter.id_by_name(res.app.AsStr());
            if (ldr::INVALID_ID == id)
            {
                log::Log(Severity::ERROR, "GetAppResolvers : Recieved AppId is invalid");
                return StdReturnType::INVALID_ARGUMENTS;
            }

            AplResolver.app = app_inst_id::FromId(id);
            AplResolver.type = res.type;
            TRY(resolvers.try_push_back(AplResolver));
        }
        ResByShortName.clear();
        return StdReturnType::OK;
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

        if (ins->staticData.get_resolver_type(i, dependency_type) < 0) // Not covered: We only iterate over inbounds indices, so it can't be out of bounds.
        {
            return StdReturnType::GENERAL_ERROR; // Not covered: We only iterate over inbounds indices, so it can't be out of bounds.
        }

        utils::Dependency<AppInstId> AplDependency(AppInstId::INVALID, utils::DependencyType::RUNNING);

        AplDependency.app = app_inst_id::FromId(dependency_id);

        switch (dependency_type)
        {
            case ldr::Dependency::Type::RUNNING:
            {
                AplDependency.type = utils::DependencyType::RUNNING;
                break;
            }
            case ldr::Dependency::Type::TERMINATED:
            {
                AplDependency.type = utils::DependencyType::TERMINATED;
                break;
            }
            default:
            {
                rv = StdReturnType::GENERAL_ERROR;
                break;
            }
        }

        // We already checked if the vector is big enough
        (void)resolvers.try_push_back(AplDependency);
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
    char* processName = nullptr;
    cfgldr::IConfigLoaderDriver::ShortName processShortName;
    cfgldr::IConfigLoaderDriver::ShortName processCurrentStartupConfigName;

    if (appId < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    InstancePriv* const ins = db.instance_getter.obj_by_id(static_cast<ldr::id_t>(appId));

    if (nullptr == ins)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    TRY_MSG(GetProcessName(appId, &processName), "GetAppInfo : Failed to get Process name");

    if(nullptr == processName)
    {
        log::Log(exm::Severity::ERROR, "GetAppInfo : process name is null");
        return StdReturnType::GENERAL_ERROR;
    }

    TRY_MSG(processShortName.TrySetNonEmptyStr(processName), "GetAppInfo: Failed to set the Process short name");
    TRY_MSG(GetAppCurrentStartupConfigurationName(appId, processCurrentStartupConfigName), "GetAppInfo: Failed to get the startup configuration name");

    if (StdReturnType::OK == configGetter.GetAppInfo(processShortName, appInfo, processCurrentStartupConfigName))
    {
        return StdReturnType::OK;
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

StdReturnType ManifestFrontEnd::FuncGroupState_Remove(const char* FGState_name, FuncGroupId fgid)
{
    return fgData.FuncGroupState_Remove(FGState_name, fgid);
}

ResourceGroupId ManifestFrontEnd::ResourceGroup_GetOrCreate(const char* ResGrp_name)
{
    return resGrpData.ResourceGroup_GetOrCreate(ResGrp_name);
}

StdReturnType ManifestFrontEnd::ResourceGroup_SetBudget(ResourceGroupId rgid, uint8_t min_guarantee, uint8_t max_budget)
{
    return resGrpData.ResourceGroup_SetBudget(rgid, min_guarantee, max_budget);
}

StdReturnType ManifestFrontEnd::ResourceGroup_SetWindowSize(uint16_t windowSize)
{
    return resGrpData.ResourceGroup_SetWindowSize(windowSize);
}

FuncGroupStateId ManifestFrontEnd::FuncGroupState_GetOrCreate(const char* FGState_name, FuncGroupId fgid)
{
    return fgData.FuncGroupState_GetOrCreate(FGState_name, fgid);
}

StdReturnType ManifestFrontEnd::GetListOfAppByRole(utils::AppRole role, AppInstIds& appInstIds)
{
    for (ldr::id_t i = 0; i < static_cast<int32_t>(mfe::MAX_INSTANCES); i++)
    {
        InstancePriv* const ins = db.instance_getter.obj_by_id(i);
        if ((nullptr != ins) && (ins->staticData.approle.Contains(role))) // Not covered: We only iterate over inbounds indices, so it can't be out of bounds.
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
        if ((nullptr != ins) && (ldr::InstanceState::INSTALLED == ins->staticData.state_machine.get_state())) // Not covered: We only iterate over inbounds indices, so it can't be out of bounds.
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

StdReturnType ManifestFrontEnd::GetProcessRegisteredFuncGroup(AppInstId appId, FuncGroupId& funcGroupId){
    // NOTE(Sarmis) this appId checking and casting to instance
    // should be isolated in a GetSafeInstance function
    if (appId < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    InstancePriv* const ins = db.instance_getter.obj_by_id(static_cast<id_t>(appId));

    if (nullptr == ins)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    funcGroupId = ins->staticData.GetRegisteredFuncGroup();

    return StdReturnType::OK;
}

StdReturnType ManifestFrontEnd::GetProcessState(AppInstId appId, FuncGroupStateId& funcGroupStateId){
    if (appId < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    InstancePriv* const ins = db.instance_getter.obj_by_id(static_cast<id_t>(appId));

    if (nullptr == ins)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    funcGroupStateId = ins->staticData.GetStateId();

    return StdReturnType::OK;
}

StdReturnType ManifestFrontEnd::GetExecutableName(AppInstId appId, utils::exeString& executableName)
{
    if (appId < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    char* exename = nullptr;

    InstancePriv* const ins = db.instance_getter.obj_by_id(static_cast<id_t>(appId));

    if (nullptr == ins)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    /*Extracting executable name from path */
    char* const path = ins->staticData.get_path();

    /* check if the path is NULL */
    if (nullptr == path) // Not covered: get_path() never returns nullptr.
    {
        return StdReturnType::GENERAL_ERROR; // Not covered: get_path() never returns nullptr.
    }

    // The way basename is specified in POSIX requires additional memory in
    // order for it to properly return the basename. The caller however is not
    // supposed to free the memory, which means that implementations of basename
    // either can work with a limited thread local buffer or have to resort to
    // modifying the input, which all implementations have to do once the thread
    // local buffer's limited is exceeded. We therefore switch to a different
    // implementation that does not require allocating any memory at all. The
    // only case where borrowing from the input is not sufficient is when the
    // path ends in a slash. However if it ends in a slash we know that the path
    // points to a folder, which we are not interested in. We just error out in
    // that case. We make use of a preexisting check for an empty executable
    // name. If there is a slash at the end, we end up with an empty
    // executable name and thus error out.

    // Use lastSlash as an array reference to enable indexing without MISRA warnings
    char* slashFind = strrchr(path, static_cast<int>('/'));

    if (nullptr == slashFind)
    {
        exename = path;
    }
    else
    {
        auto& refSlash = exm::utils::PtrToArrayRef(slashFind);
        exename = (&refSlash[1]);
    }

    if(strnlen(exename, 1U) == 0U)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    // improve return value handling.
    static_cast<void>(executableName.TrySetNonEmptyStr(exename));
    return StdReturnType::OK;
}

StdReturnType ManifestFrontEnd::GetExecInstancePath(AppInstId appId, utils::exeString& ptrPath)
{
    if (appId < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    char* pathTmp = nullptr;

    InstancePriv* const ins = db.instance_getter.obj_by_id(static_cast<ldr::id_t>(appId));

    if (nullptr == ins)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    pathTmp = ins->staticData.get_path();

    /* check if the path is NULL or empty */
    if ((nullptr == pathTmp) || (0U == strnlen(pathTmp, 1U))) // Not covered: get_path() never returns nullptr.
    {
        return StdReturnType::GENERAL_ERROR;
    }
    // improve return value handling.
    static_cast<void>(ptrPath.TrySetNonEmptyStr(pathTmp));
    return StdReturnType::OK;
}

StdReturnType ManifestFrontEnd::GetCurrentWorkingDir(AppInstId appId, utils::wdString& appCwd, size_t appCwdsize)
{
    // Get the path of the application instance
    char cwdChar[utils::MAX_DIR_SIZE];
    utils::exeString pathStr;
    char const format[3] = "%s";

    if (appId < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if (StdReturnType::OK != GetExecInstancePath(appId, pathStr))
    {
        return StdReturnType::GENERAL_ERROR;
    }

    char* const lastSlash = strrchr(const_cast<char*>(pathStr.AsStr()), static_cast<int>('/'));

    // Find the last slash in the path of the application instance
    if (nullptr == lastSlash)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    // Get the size of the path without the executable
    size_t const pathLengthNoExec = utils::GetPtrDiffUnsigned(lastSlash, const_cast<char*>(pathStr.AsStr())) + 1U;

    // Check if path without the executable fits into appWd array (including null character '\0')
    // and if it is not empty (length has to be greater than 1)
    if (((pathLengthNoExec + 1U) > appCwdsize) || (pathLengthNoExec < 2U))
    {
        return StdReturnType::GENERAL_ERROR;
    }

    // Copy path without executable into out parameter for working directory of the application
    // instance
    if (snprintf(cwdChar, pathLengthNoExec, format, pathStr.AsStr()) < 0) // Not covered: -1 is only returned for an encoding error, which only happens for wide strings, that are not used here.
    {
        log::Log(Severity::ERROR, "snprintf failed");
        return StdReturnType::GENERAL_ERROR; // Not covered: -1 is only returned for an encoding error, which only happens for wide strings, that are not used here.
    }
    // improve return value handling.
    static_cast<void>(appCwd.TrySetNonEmptyStr(cwdChar));
    if(strnlen(appCwd.AsStr(), 1U) == 0U)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    return StdReturnType::OK;
}

StdReturnType ManifestFrontEnd::GetExecInstanceArgv(
    AppInstId appId, char**& argvBuffer, uint32_t arrsize, uint32_t& cntElements)
{
    cntElements = 0U;
    if (appId < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (arrsize <= 0U)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    InstancePriv* const ins = db.instance_getter.obj_by_id(static_cast<ldr::id_t>(appId));
    if (nullptr == ins)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    // Use argv as an array reference to enable indexing without MISRA warnings
    //auto& argv = exm::utils::PtrToArrayRef(ins->staticData.arguments.get_argv());

    auto argv_from_cache = ins->staticData.arguments.get_argv();
    uint32_t const count = ins->staticData.arguments.get_argc();

    if (count > arrsize)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    argvBuffer = argv_from_cache;

    cntElements = count;

    return StdReturnType::OK;
}

StdReturnType ManifestFrontEnd::GetExecInstanceEnvp(
    AppInstId appId, char**& envVars, uint32_t arrsize, uint32_t& cntElements)
{
    cntElements = 0U;
    if (appId < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if (arrsize <= 0U)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    InstancePriv* const ins = db.instance_getter.obj_by_id(static_cast<ldr::id_t>(appId));

    if (nullptr == ins)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    // Use envp as an array reference to enable indexing without MISRA warnings
    //auto& envp_from_cache = exm::utils::PtrToArrayRef(ins->staticData.envars.get_envp());
    auto envp_from_cache = ins->staticData.envars.get_envp();
    uint32_t const count = ins->staticData.envars.get_envcount();

    if (count > arrsize)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    envVars = envp_from_cache;

    cntElements = count;

    return StdReturnType::OK;
}

StdReturnType ManifestFrontEnd::GetExecInstanceAttr(AppInstId appId, utils::ExecInstanceAttr& info)
{
    if (appId < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    const InstancePriv* const ins = db.instance_getter.obj_by_id(static_cast<ldr::id_t>(appId));
    if (nullptr == ins)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    info = ins->staticData.instattr;

    return StdReturnType::OK;
}

StdReturnType ManifestFrontEnd::GetProcessStaticAttributes(const AppInstId appId, size_t appCwdsize, uint8_t max_arguments, uint8_t max_envvars, utils::ProcessStaticAttributes& attr)
{
    char* processName = nullptr;
    cfgldr::IConfigLoaderDriver::ShortName processShortName;
    cfgldr::IConfigLoaderDriver::ShortName processCurrentStartupConfigName;

    if (appId < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    TRY_MSG(GetProcessName(appId, &processName), "GetProcessStaticAttributes : Failed to get Process name");

    if(nullptr == processName)
    {
        log::Log(exm::Severity::ERROR, "GetProcessStaticAttributes : process name is null");
        return StdReturnType::GENERAL_ERROR;
    }

    TRY_MSG(processShortName.TrySetNonEmptyStr(processName), "GetProcessStaticAttributes: Failed to set the Process short name");
    TRY_MSG(GetAppCurrentStartupConfigurationName(appId, processCurrentStartupConfigName), "GetOricessStatucAttributes: Failed to get the startup configuration name");

    if(StdReturnType::OK == configGetter.GetStaticAttr(processShortName, attr, processCurrentStartupConfigName))
    {
        return StdReturnType::OK;
    }

    InstancePriv* const ins = db.instance_getter.obj_by_id(static_cast<id_t>(appId));

    if (nullptr == ins)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if(StdReturnType::OK != GetExecutableName(appId, attr.execName))
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if(StdReturnType::OK != GetExecInstancePath(appId, attr.execPath))
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if(StdReturnType::OK != GetCurrentWorkingDir(appId, attr.execCwd, appCwdsize))
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if(StdReturnType::OK != GetExecInstanceArgv(appId, attr.execArgv, max_arguments, attr.argvCount))
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if (attr.argvCount > max_arguments)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if(StdReturnType::OK != GetExecInstanceEnvp(appId, attr.execEnvVars, max_envvars, attr.envCount))
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if (attr.envCount > max_envvars)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if(StdReturnType::OK != GetExecInstanceAttr(appId, attr.execInstAttrinfo))
    {
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType ManifestFrontEnd::SetAppCurrentState(const AppInstId appId, FuncGroupStateId fgstate) {
    if (appId < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    InstancePriv* const ins = db.instance_getter.obj_by_id(static_cast<ldr::id_t>(appId));

    if (nullptr == ins)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    // improve return value handling.
    static_cast<void>(ins->staticData.SetCurrentState(fgstate));

    return StdReturnType::OK;
}

StdReturnType ManifestFrontEnd::SetAppCurrentStartupConfigurationName(const AppInstId appId, cfgldr::IConfigLoaderDriver::ShortName configurationName){
    ldr::InstanceIf* instanceif = GetAppInstanceById(static_cast<ldr::id_t>(appId));
    if(!instanceif){
        return StdReturnType::INVALID_ARGUMENTS;
    }

    ldr::Instance* instance = static_cast<ldr::Instance*>(instanceif);
    // improve return value handling.
    static_cast<void>(instance->SetCurrentStartupConfiguration(configurationName));

    return StdReturnType::OK;
}

StdReturnType ManifestFrontEnd::SetAppCurrentStartupConfigurationNameFromStateName(const AppInstId appId, cfgldr::IConfigLoaderDriver::ShortName stateName){
    cfgldr::IConfigLoaderDriver::ShortName configurationName;
    TRY_MSG(GetStartupConfigurationNameFromState(appId, stateName, configurationName), "SetAppCurrentStartupConfigurationNameFromStateName - cannot get startup config from appid");
    log::Log(Severity::INFO, "Startup configuration adjusted to state: %s", configurationName.AsStr());
    return SetAppCurrentStartupConfigurationName(appId, configurationName);
}

StdReturnType ManifestFrontEnd::GetAppCurrentStartupConfigurationName(const AppInstId appId, cfgldr::IConfigLoaderDriver::ShortName& configurationName){
    ldr::InstanceIf* instanceif = GetAppInstanceById(static_cast<ldr::id_t>(appId));
    if(!instanceif){
        return StdReturnType::INVALID_ARGUMENTS;
    }

    ldr::Instance* instance = static_cast<ldr::Instance*>(instanceif);
    char* state = instance->get_current_startupconfigname();

    TRY_MSG(configurationName.TrySetStr(state), "GetAppCurrentStartupConfigurationName - could not set string");

    return StdReturnType::OK;
}

StdReturnType ManifestFrontEnd::GetStartupConfigurationNameFromState(const AppInstId appId, cfgldr::IConfigLoaderDriver::ShortName fgState, cfgldr::IConfigLoaderDriver::ShortName& configurationName) {
    ldr::InstanceIf* instanceif = GetAppInstanceById(static_cast<ldr::id_t>(appId));
    if(!instanceif){
        return StdReturnType::INVALID_ARGUMENTS;
    }

    ldr::Instance* instance = static_cast<ldr::Instance*>(instanceif);
    return instance->GetStartupConfigurationNameFromState(fgState, configurationName);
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

    return &priv->getInstance();
}

StdReturnType ManifestFrontEnd::CheckDependencyError( FuncGroupId funcGroupId, FuncGroupStateId state, AppInstId application)
{
    return fgData.CheckDependencyError(funcGroupId, state, application);
}

StdReturnType ManifestFrontEnd::GetNumberOfRestartAttempts(const AppInstId appId, uint32_t& numberOfRestartAttempts) {
    ldr::InstanceIf* instanceif = GetAppInstanceById(static_cast<ldr::id_t>(appId));
    if(!instanceif){
        return StdReturnType::INVALID_ARGUMENTS;
    }

    ldr::Instance* instance = static_cast<ldr::Instance*>(instanceif);
    numberOfRestartAttempts = instance->GetNumberOfRestartAttempts();
    return StdReturnType::OK;
}

} /* namespace mfe */
} /* namespace exm */
