//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      ManifestFrontEnd.hpp
/// @brief     interface to the SCL component
/// @copyright Robert Bosch GmbH  2017
/// @author    Arnaud Riess

#ifndef MANIFESTFRONTEND_HPP_INCLUDED
#define MANIFESTFRONTEND_HPP_INCLUDED

#ifndef EXM_AR_VERSION_R2011
#define EXM_AR_VERSION_R2011 0
#endif

#ifndef EXM_AR_VERSION_R2111
#define EXM_AR_VERSION_R2111 0
#endif

#ifndef EXM_AR_VERSION_R1911
#define EXM_AR_VERSION_R1911 0
#endif

#ifndef EXM_CONFIG_TYPE_ECUCFG
#define EXM_CONFIG_TYPE_ECUCFG 0
#endif

#ifndef EXM_CONFIG_TYPE_FLATCFG
#define EXM_CONFIG_TYPE_FLATCFG 0
#endif

#include "apl/IAppInstPropertiesAccessor.hpp"
#include "fga/IFuncGroupStaticDataAccessor.hpp"
#include "fga/IFuncGroupUniqueIdTranslator.hpp"
#include "fga/IShutdownAccessor.hpp"
#include "ldr/IAppInstanceFuncGroupRegistration.hpp"
#include "ldr/ILoaderRegistrar.hpp"
#include "../inc/ldr/Instance.hpp"
#include "mfe/Database.hpp"
#include "mfe/FuncGroupData.hpp"
#include "mfe/Getter.hpp"
#include "mfe/IFuncGroupData.hpp"
#include "mfe/IResourceGroupData.hpp"
#include "mfe/ResourceGroupData.hpp"
#include "prd_base/IExecInstanceStaticDataAccessor.hpp"
#include "prd_base/IResourceGroupStaticDataAccessor.hpp"
#include "utils/AppRole.hpp"
#include "utils/IMutex.hpp"
#include "utils/String.hpp"
#include "utils/ResourceGroupId.hpp"
#include "utils/Dependency.hpp"
#include "log/ILogStaticDataAccessor.hpp"
#include "utils/AppInstId.hpp"
#include "em_base/IEarlyAppAccessor.hpp"

#if (EXM_AR_VERSION_R1911) || (EXM_AR_VERSION_R2011) || (EXM_AR_VERSION_R2111)
#include "cfgldr/ConfigGetter.hpp"
#include "cfgldr/IFunctionDependencies.hpp"
#if (EXM_CONFIG_TYPE_ECUCFG)
#include "cfgldr/EcuCfgUtils.hpp"
#else
#include "cfgldr/FlatCfgUtils.hpp"
#endif
#endif

#include <stdint.h>

namespace exm
{
namespace mfe
{
/// @class ManifestFrontEnd
/// @brief Main class of the Manifest Front End functionality
class ManifestFrontEnd : public fga::IFuncGroupStaticDataAccessor,
                         public fga::IFuncGroupUniqueIdTranslator,
                         public apl::IAppInstPropertiesAccessor,
                         public IFuncGroupData,
                         public IResourceGroupData,
                         public prd::IExecInstanceStaticDataAccessor,
                         public prd::IResourceGroupStaticDataAccessor,
                         public ldr::ILoaderRegistrar,
                         public em::IEarlyAppAccessor,
                         public fga::IShutdownAccessor,
                         public log::ILogStaticDataAccessor,
                         public cfgldr::IFunctionDependencies
{
public:
    ManifestFrontEnd() = delete;

    ManifestFrontEnd(utils::IMutex& fdLock_)
        : fga::IFuncGroupStaticDataAccessor()
        , fga::IFuncGroupUniqueIdTranslator()
        , apl::IAppInstPropertiesAccessor()
        , IFuncGroupData()
        , IResourceGroupData()
        , prd::IExecInstanceStaticDataAccessor()
        , prd::IResourceGroupStaticDataAccessor()
        , ldr::ILoaderRegistrar()
        , em::IEarlyAppAccessor()
        , fga::IShutdownAccessor()
        , log::ILogStaticDataAccessor()
        , cfgldr::IFunctionDependencies()
        , db()
        , fgData()
        , resGrpData()
        , fdLock(fdLock_)
        , provider()
#if(EXM_AR_VERSION_R1911) || (EXM_AR_VERSION_R2011) || (EXM_AR_VERSION_R2111)
#if (EXM_CONFIG_TYPE_ECUCFG)
        , ecuCfgUtils()
        , configGetter(ecuCfgUtils)
#else
        , flatCfgUtils()
        , configGetter(flatCfgUtils)
#endif
#endif
    {
        // create default resource group with minimum budget set to 0 and max to 100
        (void)ManifestFrontEnd::ResourceGroup_GetOrCreate(utils::MACHINE_RESOURCE_GROUP_NAME);
        log::Log(Severity::INFO, "ManifestFrontEnd created"); // function can be typecast with void as we are creating just
                                                              // a default resource group and there is no further use of return value.
    }                                                         ///< @brief ManifestFrontEnd constructor.

    ~ManifestFrontEnd() override { } // Not covered: Only the deleting destructor is not covered. We don't use the heap.

    /// @brief No copy constructor / assignment operator needed.
    ManifestFrontEnd(const ManifestFrontEnd&) = delete;

    /// @brief No copy constructor / assignment operator needed.
    ManifestFrontEnd& operator=(ManifestFrontEnd&) = delete;

    // rule of five
    ManifestFrontEnd(ManifestFrontEnd&&) = delete;
    ManifestFrontEnd& operator=(ManifestFrontEnd&&) = delete;

    StdReturnType
    install_instance(ldr::Instance& ins_ref); ///< @brief Install an object into the database.

    StdReturnType
    uninstall_instance(ldr::Instance& ins_ref); ///< @brief Uninstall an object from the database.

    /// @brief Retrieve a reference to the database.
    /// @return Reference to the database
    Database& getDb() { return db; }

    /// @brief Instance getter interface.
    /// @return pointer to an instance
    InstanceGetter& inst_getter() { return db.instance_getter; }

    /// @brief Access an already created app instance by its name.
    /// @return The app ID with the given name.
    /// @retval INVALID_ID if app not found
    /// @retval any other value, success
    AppInstId GetAppIDByName(const char* name) override;

    /// @brief Access an already created app instance by its name.
    /// @return The app instance with the given name.
    /// @retval nullptr is returned if an app instance with the given name does not exist.
    /// @retval any other value, success
    ldr::InstanceIf* GetAppInstanceByName(const char* name) override;

    /// @brief Retrieve the list of application instance ids of a function group state
    /// @param[in]   id                  Function Group ID
    /// @param[in]   funcGroupStateId    Function Group State ID
    /// @param[out]  appInstIdList       Pointer to store the retrieved application instance id list
    /// @param[out]  appInstIdListSize   Size of appInstIdList
    /// @param[in]   appInstIdListMaxSize Number of app instances in appInstIdList
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType GetListOfAppInstanceIDs(
        const FuncGroupId& id,
        const FuncGroupStateId& funcGroupStateId,
        AppInstId* const appInstIdList,
        uint32_t* appInstIdListSize,
        uint32_t appInstIdListMaxSize) override;

    /// @brief Retrieve the list of function group ids which reference the provided application instance id.
    /// @param[in]   id               Application Instance Id
    /// @param[out]  funcGroupIds     Reference to FuncGroupId vector
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType GetListOfFuncGroupIdsByAppId(
        const AppInstId& id,
        FuncGroupIds& funcGroupIds) override;

    /// @brief Retrieve the list of function group ids which are configured in the system
    /// @param[out]  funcGroupIdList     Pointer to store the retrieved function group id list
    /// @param[out]  funcGroupIdListSize Size of funcGroupIdList
    /// @param[in]   funcGroupIdListMaxSize Max Number of func group in  funcGroupIdMaxListSize
    /// @return  OK for success, any other value for error
    StdReturnType GetListOfFuncGroupIds(
        FuncGroupId* const funcGroupIdList,
        uint32_t* funcGroupIdListSize,
        const uint32_t funcGroupIdListMaxSize) override;

    /// @brief Get the Function Group Name
    ///
    /// @param[in]  funcGroupId            Function Group Id
    /// @param[out] funcGroup              Reference to the Function Group
    ///
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    ///
    StdReturnType
    GetFuncGroup(FuncGroupId funcGroupId, fga::FuncGroupName& funcGroupName) override;

    /// @brief Get the Function Group Id
    /// @param[in]   functionGroup           Pointer to the Function Group
    /// @return  FuncGroupId                 Function Group Id
    FuncGroupId GetFuncGroupId(const char* const functionGroup) override;

    /// @brief Retrive the Function Group state name.
    /// @param[in]   funcGroupId         ID of the Function Group
    /// @param[in]   funcGroupStateId    ID of the Function Group State
    /// @param[out]  funcGroupState      Reference to a buffer to store the Function Group State
    /// @return StdReturnType
    StdReturnType GetFuncGroupState(
        FuncGroupId funcGroupId,
        FuncGroupStateId funcGroupStateId,
        fga::FuncGroupStateName& funcGroupStateName) override;

    /// @brief Get the Function Group State Id
    /// @param[in] funcGroupId            Function Group Id
    /// @param[in] funcGroupState         Pointer to Function Group State
    /// @return  FuncGroupStateId         Function Group State Id
    FuncGroupStateId GetFuncGroupStateId(FuncGroupId funcGroupId, const char* const funcGroupState) override;

    /// Get the Application Dependencies
    ///
    /// @param[in]    appId Application Instance Id for which we request the dependencies
    /// @param[out]   dependencies Reference to Dependency vector
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType GetAppDependencies(const AppInstId appId, DependenciesWithAppId& dependencies) override;

    ///  Get the Application Resolvers
    ///
    /// @param[in]    appId Application Instance Id for which we request the resolvers
    /// @param[out]   resolvers Reference to the Dependency vector
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType GetAppResolvers(const AppInstId appId, ResolversWithAppId& resolvers) override;

    ///  Get the Application Info. This is a common realization of both interfaces
    ///  IExecInstanceStaticDataAccessor and IAppInstPropertiesAccessor
    ///
    /// @param[in]    appId                   Application Instance Id
    /// @param[out]   appInfo                 Reference to an Application Information object
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType GetAppInfo(const AppInstId appId, utils::ApplicationInfo& appInfo) override;

    /// @brief Get the instance/process name for application instance
    /// @param[in]    appId                Application Instance Id
    /// @param[out]   processName          Application instance/process Name
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType GetProcessName(AppInstId appId, char** processName) override;

    /// @brief Get the instance/process function group state id
    /// @param[in]    appId                     Application Instance Id
    /// @param[out]   funcGroupStateId          Application instance/process function group state id
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType GetProcessState(AppInstId appId, FuncGroupStateId& funcGroupStateId) override;

    /// @brief Get the instance/process function group id
    /// @param[in]    appId                Application Instance Id
    /// @param[out]   funcGroupId          Application instance/process function group id
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType GetProcessRegisteredFuncGroup(AppInstId appId, FuncGroupId& funcGroupId) override;

    /// @brief Get the executable name for application instance
    /// @param[in]    appId                   Application Instance Id
    /// @param[out]   executableName          Path of the App Instance
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType GetExecutableName(AppInstId appId, utils::exeString& executableName) override;

    /// @brief Retrieve Execution Instance Path.
    /// @param[in]  appId   Application ID
    /// @param[out] ptrPath Pointer to a buffer to store the Execution Instance Path
    /// @return StdReturnType
    /// @retval  OK                 OK
    /// @retval  GENERAL_ERROR      Error occurred
    StdReturnType GetExecInstancePath(AppInstId appId, utils::exeString& ptrPath);

    /// @brief Get the  working directory for application instance
    /// @param[in]    appId         Application Instance Id
    /// @param[out]   appWd         Working directory of the App Instance
    /// @param[in]    appWdsize     Size of the appWd array
    /// @return  StdReturnType
    /// @retval  OK                 OK
    /// @retval  GENERAL_ERROR      Error occurred
    StdReturnType GetCurrentWorkingDir(AppInstId appId, utils::wdString& appCwd, size_t appCwdsize);

    /// @brief Get the Argument vector for application instance
    /// NOTE: Does not do the null termination
    /// @param[in]    appId             Application Instance Id
    /// @param[out]   argvBuffer        Argv buffer of the App Instance
    /// @param[in]    arrsize           Argv buffer max size
    /// @param[out]   cntElements       Number of copied elements excluding terminating NULL
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType GetExecInstanceArgv(
        AppInstId appId, char**& execAgrv, uint32_t arrsize, uint32_t& cntElements);

    /// @brief Get the Environment variables for the application instance
    /// NOTE: Does not do the null termination
    /// @param[in]    appId         Application Instance Id
    /// @param[out]   envpBuffer    Environment variable list of the App Instance
    /// @param[in]    arrsize       Environment variable buffer max size
    /// @param[out]   cntElements   Number of copied elements
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType GetExecInstanceEnvp(
        AppInstId appId, char**& envVars, uint32_t arrsize, uint32_t& cntElements);

    /// @brief Get the Application instance atrtibute
    /// @param[in]    appId                   Application Instance Id
    /// @param[out]   info                    Application instance attribute info
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType GetExecInstanceAttr(AppInstId appId, utils::ExecInstanceAttr& info);

    /// @brief Get the Application instance attribute
    /// @param[in]    appId                   Application Instance Id
    /// @param[in]    appCwdSize              Application current working directory length
    /// @param[in]    max_arguments           Application max number of arguments
    /// @param[in]    max_envvars             Application max number of environment variables
    /// @param[out]   attributes              Application instance attribute info
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType GetProcessStaticAttributes(AppInstId appId, size_t appCwdsize, uint8_t max_arguments, uint8_t max_envvars, utils::ProcessStaticAttributes& attributes) override;

    /// @brief Get the list of application based on their roles
    /// @param[in]   role                    Application role
    /// @param[out]  appInstIds              Reference to vector of AppInstId
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType GetListOfAppByRole(utils::AppRole role, AppInstIds& appInstIds) override;

    /// @brief Get the full list of configured applications.
    /// @param[out]  appInstIds              Reference to vector of AppInstId
    /// @return OK, if the list could successfully be returned, an error code otherwise.
    StdReturnType GetFullListOfApps(AppInstIds& appInstIds) override;

    /// @brief Get the Global Window size for adaptive partioning
    /// @retval  Window size
    uint16_t GetWindowSize() override;

    /// @brief Get the number of resource group
    /// @return  No.of Resource Group
    uint32_t GetNumberOfResourceGroups() override;

    /// @brief Get the Resource Group Information
    /// @param[in]    index                Index to get ResGrp Information
    /// @param[out]   rgroup               Resource Group Information based on the index
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType GetResourceGroup(uint32_t index, utils::ResourceGroup& rgroup) override;

    /// @brief Creates a new or gets an existing function group
    /// @param[in] FG_name name of the function group to be created
    /// @return FuncGroupId
    /// @retval FuncGroupId::INVALID, the operation failed
    /// @retval any other value, success
    FuncGroupId FuncGroup_GetOrCreate(const char* FG_name) override;

    /// @brief Removes an already existing function group.
    /// @param[in]  FG_name           Name of the Function Group
    /// @return     StdReturnType
    StdReturnType FuncGroup_Remove(const char* FG_name) override;

    /// @brief create a new resource group or retrieve it if exists
    /// @param[in] ResGrp_name = Resource Group name
    /// @return Resource Group id

    ResourceGroupId ResourceGroup_GetOrCreate(const char* ResGrp_name) override;

    /// @brief Sets budget for the resource group
    /// @param[in] rgid = Resource Group Id
    /// @param[in] min_guarantee = minimum guaranteed cpu time requested
    /// @param[in] max_budget  = max budget requested
    /// @return StdReturnType::OK on success, StdReturnType::GNENERAL_ERROR during error scenarios
    StdReturnType ResourceGroup_SetBudget(ResourceGroupId rgid, uint8_t min_guarantee, uint8_t max_budget) override;

    /// @brief Set Resource Group Global window size
    /// @param[in] windowSize = Resource Group name
    /// @return  StdReturnType::OK on success, StdReturnType::GNENERAL_ERROR during error scenarios
    StdReturnType ResourceGroup_SetWindowSize(uint16_t windowSize) override;

    /// @brief Creates a new or gets an existing function group state into an existing function
    /// group
    /// @param[in] FGState_name Name of the function group state to be created
    /// @param[in] fgid     ID of the referenced function group. Must already exist.
    /// @return FuncGroupStateId
    /// @retval FuncGroupStateId::INVALID, the operation failed
    /// @retval any other value, success
    FuncGroupStateId FuncGroupState_GetOrCreate(const char* FGState_name, FuncGroupId fgid) override;

    /// @brief Remove an already existing function group state from an existing function group
    /// @param[in]  FGState_name        Name of the Function Group State
    /// @param[in]  foundId             Id of the Function Group
    /// @return     StdReturnType
    StdReturnType FuncGroupState_Remove(const char* FGState_name, FuncGroupId fgid) override;

    /// @brief Remove references of a state from application instaces
    /// @param[in]  funcgroupId        Function group id where the state is
    /// @param[in]  funcGroupStateId   Function group state id from which to remove the reference
    /// @return     StdReturnType
     StdReturnType UnlinkApplicationsFromState(FuncGroupId funcgroupId, FuncGroupStateId funcGroupStateId) override;

    /// @brief Retrieve the list of function group state ids of a function group state
    /// @param[in]   f_funcGroupId                 Function Group ID
    /// @param[out]  f_pfuncGroupStateIdList        Pointer to store the retrieved function group state id list
    /// @param[out]  f_pFuncGroupStateIdListSize    Size of funcGroupStateIdList
    /// @param[in]   f_funcGroupStateIdListMaxSize Maximum number of elements possible to retrieve
    /// @retval  StdReturnType::OK or any other StdReturnType on error
     StdReturnType GetListOfFuncGroupStateIds(
        FuncGroupId f_funcGroupId,
        FuncGroupStateId* f_pFuncGroupStateIdList,
        uint32_t* f_pFuncGroupStateIdListSize,
        uint32_t f_funcGroupStateIdListMaxSize) override;

    /// @brief create a new executable instance
    /// @return pointer to a newly created instance
    /// @retval nullptr is returned if a new instance couldn't be created.
    /// @retval a valid pointer to an instance is returned on success.
    ldr::InstanceIf* getNewInstance() override;
    ldr::InstanceIf* getNewInstance(const char* name_, const char* path_) override;

    /// @brief register an instance
    /// @param[in] inst = instance to be registered
    /// @return status of the function call
    /// @retval 0 = success
    /// @retval -1 = failed
    int32_t registerInstance(ldr::InstanceIf* inst) override;

    /// @brief unregister an instance
    /// @param[in] inst = instance to be unregistered
    /// @return status of the function call
    /// @retval 0 = success
    /// @retval -1 = failed
    int32_t unregisterInstance(ldr::InstanceIf* inst) override;

    /// @brief  Get a file descriptor lock variable
    ///         This can be used to perform operations on file descriptors in a safe manner.
    /// @return file descriptor lock variable
     utils::IMutex& getFdGuard() override;

    /// @brief Access an already created app instance by its id.
    /// @return The app instance with the given id.
    /// @retval nullptr is returned if an app instance with the given id does not exist.
    /// @retval any other value, success
     ldr::InstanceIf* GetAppInstanceById(const ldr::id_t id) override;

     /// @brief Setting the current function group state for an application
     /// @param[in]   appId         ID of the application
     /// @param[in]   fgstate       ID of the Function Group State
     /// @return StdReturnType
     StdReturnType SetAppCurrentState(const AppInstId appId, FuncGroupStateId fgstate) override;

     /// @brief Setting the current startup configuration of an application
     /// @param[in]    appId                   ID of the application
     /// @param[in]    configurationName       Name of the startup configuration
     /// @return StdReturnType
     virtual StdReturnType SetAppCurrentStartupConfigurationName(const AppInstId appId, cfgldr::IConfigLoaderDriver::ShortName configurationName);

     /// @brief Setting the current startup configuration of an application from the state name
     /// @param[in]    appId                 ID of the application
     /// @param[in]    fgState               Name of the Function Group State
     /// @return StdReturnType
    StdReturnType SetAppCurrentStartupConfigurationNameFromStateName(const AppInstId appId, cfgldr::IConfigLoaderDriver::ShortName stateName) override;

    /// @brief Retrieve the current startup configuration name that an application is using
    /// @param[in]    appId                 ID of the application
    /// @param[out]   configurationName     Configuration name
    /// @return StdReturnType
     StdReturnType GetAppCurrentStartupConfigurationName(const AppInstId appId, cfgldr::IConfigLoaderDriver::ShortName& configurationName) override;

     /// @brief Retrieve the current startup configuration name that an application is using from the state name
     /// @param[in]    appId                 ID of the application
     /// @param[in]    fgState               Name of the Function Group State
     /// @param[out]   configurationName     Configuration name
     /// @return StdReturnType
     StdReturnType GetStartupConfigurationNameFromState(const AppInstId appId, cfgldr::IConfigLoaderDriver::ShortName fgState, cfgldr::IConfigLoaderDriver::ShortName& configurationName) override;

     /// @brief Retrieve the number of restart attempts an instance has
     /// @param[in]    appId                     ID of the application
     /// @param[out]   numberOfRestartAttempts   The number of restart attempts
     /// @return StdReturnType
     StdReturnType GetNumberOfRestartAttempts(const AppInstId appId, uint32_t& numberOfRestartAttempts) override;

#if (EXM_CONFIG_TYPE_ECUCFG)
         cfgldr::EcuCfgUtils& GetEcucfgUtils() override { return ecuCfgUtils; }
    #else
     cfgldr::FlatCfgUtils& GetFlatcfgUtils() override
     {
            return flatCfgUtils;
     }
#endif
        pdbp::ProcessDataBaseProvider& GetProcessDataBaseProvider() override
        {
            return provider;
        }

    /// @brief Retrieve function group id index
    /// @param[in]   funcGroupId                  Function Group ID
    /// @param[in]   state                        Function Group STATE ID
    /// @param[in]   application                  Dependent Application ID
    /// @return  StdReturnType  OK
    //retval  GENERAL_ERROR   Error occurred
    /// @traceid{SWS_EM_01001}
    /// @uptrace{RS_EM_00100}
         StdReturnType CheckDependencyError(FuncGroupId funcGroupId, FuncGroupStateId state, AppInstId application) override;

     private:
         Database
             db; ///< @brief Database object to hold and share the system and instance relevant data.
         FuncGroupData
             fgData; ///< @brief Configuration data for Function Groups and Function Group States.

         ResourceGroupData resGrpData; ///< @brief Configuration data for Resource Groups

         utils::IMutex& fdLock;

         pdbp::ProcessDataBaseProvider provider;

#if (EXM_AR_VERSION_R1911) || (EXM_AR_VERSION_R2011) || (EXM_AR_VERSION_R2111)
#if (EXM_CONFIG_TYPE_ECUCFG)
    /// @brief EcuCfg reader
    cfgldr::EcuCfgUtils ecuCfgUtils;
#else
    /// @brief FlatCfg reader
    cfgldr::FlatCfgUtils flatCfgUtils;
#endif

    /// @brief Translation class between Ecu/FlatCfgUtils and ILoaderRegistrar.
    cfgldr::ConfigGetter configGetter;
#endif
};

} // namespace mfe
} // namespace exm

#endif
