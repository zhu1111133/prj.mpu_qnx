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
//
/// @file   IFunctionDependencies.hpp
/// @brief  Definition of class IFunctionDependencies
/// @author PinTeam: Streanga Sarmis-Stefan
//====================================================================================

#ifndef EXM_IFUNCTIONDEPENDENCIES_HPP_INCLUDED
#define EXM_IFUNCTIONDEPENDENCIES_HPP_INCLUDED

#include "fga/IFuncGroupUniqueIdTranslator.hpp"
#include "em_base/IEarlyAppAccessor.hpp"
#include "fga/IFuncGroupStaticDataAccessor.hpp"
#include "cfgldr/FlatCfgUtils.hpp"
#include "ProcessDataBaseProvider.hpp"

namespace exm
{
namespace cfgldr
{

/// @class    IFunctionDependencies
/// @brief    Functions needed by the ConfigLoader
class IFunctionDependencies
{
public:
    virtual ~IFunctionDependencies() = default;

    // rule of five
    IFunctionDependencies() = default;
    IFunctionDependencies(const IFunctionDependencies&) = delete;
    IFunctionDependencies(IFunctionDependencies&&) = delete;
    IFunctionDependencies& operator=(const IFunctionDependencies&) = delete;
    IFunctionDependencies& operator=(IFunctionDependencies&&) = delete;

    /// @brief Retrieve the list of function group ids which reference the provided application instance id
    /// @param[out] f_pFuncGroupIdList C-array of FuncGroupIds
    /// @param[out] f_pFuncGroupIdListSize The number of entries in the array populated
    /// @param[in] f_funcGroupIdListMaxSize The maximum number of entries to populate
    /// @retval  StdReturnType::OK OK
    /// @retval  StdReturnType::INVALID_ARGUMENTS Invalid arguments
    virtual StdReturnType GetListOfFuncGroupIds(
            FuncGroupId* const f_pFuncGroupIdList, uint32_t* f_pFuncGroupIdListSize, const uint32_t f_funcGroupIdListMaxSize) = 0;

    /// @brief Get the Function Group Id
    ///
    /// @param[in]   functionGroup           Pointer to the Function Group
    ///
    /// @return  FuncGroupId                 Function Group Id
    ///
    virtual FuncGroupId GetFuncGroupId(const char* const functionGroup) = 0;

    /// @brief Get the Function Group Name
    ///
    /// @param[in]  funcGroupId            Function Group Id
    /// @param[out] funcGroupName          Reference to the Function Group
    ///
    /// @return  StdReturnType
    /// @retval  OK                  OK
    /// @retval  INVALID_ARGUMENTS   FuctionGroupId index is out of list range
    /// @retval  GENERAL_ERROR       Disabled FunctionGroupId
    ///
    virtual StdReturnType GetFuncGroup(FuncGroupId funcGroupId, fga::FuncGroupArPath& funcGroupName) = 0;

    /// @brief Get the Function Group State Id
    ///
    /// @param[in] funcGroupId            Function Group Id
    /// @param[in] funcGroupState         Pointer to Function Group State
    ///
    /// @return  FuncGroupStateId         Function Group State Id
    ///
    virtual FuncGroupStateId
    GetFuncGroupStateId(FuncGroupId funcGroupId, const char funcGroupState[utils::MAXSIZE_FUNC_GROUP_OR_STATE_ARPATH]) = 0;

    /// @brief Retrive the Function Group state name.
    /// @param[in]   funcGroupId         ID of the Function Group
    /// @param[in]   funcGroupStateId    ID of the Function Group State
    /// @param[out]  funcGroupState      Reference to a buffer to store the Function Group State
    /// @return StdReturnType
    virtual StdReturnType
    GetFuncGroupState(FuncGroupId funcGroupId, FuncGroupStateId funcGroupStateId, fga::FuncGroupStateArPath& funcGroupState) = 0;

    /// @brief Retrieve the list of function group state ids of a function group state
    /// @param[in]   f_funcGroupId                 Function Group ID
    /// @param[out]  f_pfuncGroupStateIdList        Pointer to store the retrieved function group state id list
    /// @param[out]  f_pFuncGroupStateIdListSize    Size of funcGroupStateIdList
    /// @param[in]   f_funcGroupStateIdListMaxSize Maximum number of elements possible to retrieve
    /// @retval  StdReturnType::OK or any other StdReturnType on error
    virtual StdReturnType GetListOfFuncGroupStateIds(
            FuncGroupId f_funcGroupId,
            FuncGroupStateId* f_pFuncGroupStateIdList,
            uint32_t* f_pFuncGroupStateIdListSize,
            uint32_t f_funcGroupStateIdListMaxSize) = 0;

    /// @brief Remove references of a state from application instaces
    /// @param[in]  funcGroupId        Function group id where the state is
    /// @param[in]  funcGroupStateId   Function group state id from which to remove the reference
    /// @return     StdReturnType
    virtual StdReturnType UnlinkApplicationsFromState(FuncGroupId funcGroupId, FuncGroupStateId funcGroupStateId) = 0;

    /// @brief remove an already existing function group
    /// @param[in] FG_name name of the function group
    /// @return StdReturnType::OK on success StdReturnType::GNENERAL_ERROR on failures
    virtual StdReturnType FuncGroup_Remove(const char* FG_name) = 0;

    /// @brief create a new function group or retrieve it if exists
    /// @param[in] FG_name name of the function group
    /// @return id of the function group
    virtual FuncGroupId FuncGroup_GetOrCreate(const char* FG_name) = 0;

    /// @brief create a new function group or retrieve it if exists
    /// @param[in] foundId = function group id
    /// @param[in] FGState_name = state name
    /// @return function group state id
    virtual FuncGroupStateId FuncGroupState_GetOrCreate(const char* FGState_name, FuncGroupId foundId) = 0;

    /// @brief Remove an already existing function group state from an existing function group
    /// @param[in]  FGState_name        Name of the Function Group State
    /// @param[in]  foundId             Id of the Function Group
    /// @return     StdReturnType
    virtual StdReturnType FuncGroupState_Remove(const char* FGState_name, FuncGroupId foundId) = 0;

    /// @brief Get the full list of configured applications.
    /// @param[out]  appInstIds              Reference to vector of AppInstId
    /// @return OK, if the list could successfully be returned, an error code otherwise.
    virtual StdReturnType GetFullListOfApps(AppInstIds& appInstIds) = 0;

    /// @brief register the instance
    /// @param[in]  instance = Instance name
    /// @retval -1   error
    /// @retval 0    succesful
    virtual int32_t registerInstance(ldr::InstanceIf* instance) = 0;

    /// @brief unregister the instance
    /// @param[in]  instance = Instance name
    /// @retval -1   error
    /// @retval 0    succesful
    virtual int32_t unregisterInstance(ldr::InstanceIf* instance) = 0;

    /// @brief unregister the instance
    /// @param[in]  instance = Instance name
    /// @param[in] name_ = Name of the Process
    /// @param[in] path_ = Path to the executable
    /// @retval -1   error
    /// @retval 0    succesful
    virtual int32_t reloadregisterInstance(ldr::InstanceIf* instance, const char* name_, const char* path_) = 0;

    /// @brief Access an already created app instance by its name.
    /// @return The app instance with the given name.
    /// @retval nullptr is returned if an app instance with the given name does not exist.
    /// @retval any other value, success
    virtual ldr::InstanceIf* GetAppInstanceByName(const char* name) = 0;

    /// @brief Access an already created app instance by its name.
    /// @return The app ID with the given name.
    /// @retval INVALID_ID if app not found
    /// @retval any other value, success
    virtual AppInstId GetAppIDByName(const char* name) = 0;

    /// @brief Access an already created app instance by its id.
    /// @return The app instance with the given id.
    /// @retval nullptr is returned if an app instance with the given id does not exist.
    /// @retval any other value, success
    virtual ldr::InstanceIf* GetAppInstanceById(const ldr::id_t id) = 0;

    /// @brief create a new executable instance
    /// @param[in] name_ = Name of the Process
    /// @param[in] path_ = Path to the executable
    /// @return pointer to the newly created instance
    virtual ldr::InstanceIf* getNewInstance(const char* name_, const char* path_) = 0;

    /// @brief add function group state
    /// @param[in]   f_pInstIf            registered instance
    /// @param[in]   f_funcGroupId      Function Group ID
    /// @param[in]   f_funcGroupStateId Function Group State ID
    /// @return status of the function call
    /// @retval 0    success
    /// @retval -1   failed
    virtual int32_t AddFuncGroupState(ldr::InstanceIf* f_pInstIf, FuncGroupId f_funcGroupId, FuncGroupStateId f_funcGroupStateId) = 0;

    /// @brief checks if it is assigned to more than one Function Group
    /// @param[in]   f_appId             ID of the application
    /// @return bool
    /// @retval true true
    /// @retval false false
    virtual bool IsAssignedMoreThanOneFg(AppInstId f_appId) = 0;

    /// @brief Get the flatbuffer from the manifest
    /// @return returns a reference to the flatcfg object
    virtual FlatCfgUtils& GetFlatcfgUtils() = 0;

    virtual pdbp::ProcessDataBaseProvider& GetProcessDataBaseProvider() = 0;
};

} // namespace cfgldr
} // namespace exm

#endif
